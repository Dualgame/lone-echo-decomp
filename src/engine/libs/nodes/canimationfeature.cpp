#include "nodes/canimationfeature.h"
#include "gs/cgscene.h"
#include "gs/cgsceneresource.h"
#include "essentials/cmemorycontext.h"
#include <new>
#include "nodes/cmodel.h"
#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/runtime/data/cshapelist.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include "engine/libs/nodes/cskinningfeature.h"
#include "engine/libs/nodes/cattachmentfeature.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
int CAnimationFeature::InstallIfRequired(CModel &model, const CModelLoadOptions &)
{
    if (static_cast<CGSceneResource *>(model.scene.resource)->data.flags.True(1)) {
        if (int erval = model.InstallFeature(eAnimationFeature, RAD_NEW(CAnimationFeature)))
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
CAnimationFeature::CAnimationFeature() : skeleton(nullptr),boxparentjoint(~0u) {}
}

namespace NRadEngine {
int CAnimationFeature::InitializeHeartbeat(const CModelLoadOptions &options)
{
    CGScene &scene = model->Scene();
    int erval = controller.Initialize(model->assetname, &scene.Data().CachedJoints(), options.evallookuptype);
    if (erval)
        return erval;
    skeleton = &controller.Skeleton().SkelData();
    const unsigned int boxidx = scene.Data().BoundingBoxIndex();
    if (boxidx != 0xffffffff) {
        const CShapeList &shapelist = scene.Data().ShapeList();
        const CBoxData *boxdata = shapelist.Box(boxidx);
        boundingbox = boxdata->box;
        if (boxdata->parent == kEmptySymbol)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/canimationfeature.cpp", 0x50, RAD_SYM("RAD:DATA ERROR"), "No parent joint specified for model bounding box");
        boxparentjoint = JointIndex(boxdata->parent);
    }
    return CModelFeature::InitializeHeartbeat(options);
}
}

namespace NRadEngine {
int CAnimationFeature::Shutdown() {
    boxparentjoint = 0xffffffff;
    RAD_RETURN_ON_ERROR(controller.Shutdown());
    return 0;
}
}

namespace NRadEngine {
void CAnimationFeature::SetJointAndChildren(unsigned int index, const CTransfQ &value)
{
    CAnimPose &pose = controller.CurrentPose();
    const CSkeletonData &skel = pose.Skeleton();
    const CTable<SSkeletonJoint> &jointhierarchy = skel.JointTree();
    CTransfQ *posejoints = pose.TransformUsage((EAnimChannelUsage)0);
    unsigned int parent = skel.JointTree()[index].parent;
    if (parent == (unsigned int)-1)
        parent = skel.ZeroJoint();
    if (parent != (unsigned int)-1) {
        const unsigned __int64 numjoints = pose.CountUsage((EAnimChannelUsage)0);
        CThreadData<CStackAllocator, 0> salloc;
        CTransfQ *tempjoints = (CTransfQ *)salloc->DirectAlloc(numjoints * sizeof(CTransfQ), 0);
        CAnimPose::ToJointSpace<CTransfQ>(tempjoints, posejoints, skel, posejoints[index], jointhierarchy[index].firstchild);
        posejoints[index] = value;
        CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, value, jointhierarchy[index].firstchild);
        salloc->DirectFree((const char *)tempjoints, 0);
    } else {
        controller.CurrentPose().SetJoint(index, value);
    }
}
}

namespace NRadEngine {
void CAnimationFeature::UpdateBounds() {
    if (boxparentjoint != 0xffffffff) {
        CTransfQ jointxf;
        Joint(boxparentjoint, jointxf);
        const COBB obb = boundingbox.Transform(jointxf);
        CGScene & scene = model->Scene();
        scene.SetActorBox(obb);
        scene.SetBoundingSphere(CSphere::Bounding(obb));
    }
}
}

namespace NRadEngine {
void CAnimationFeature::OnSimulation(float elapsed)
{
    if (flags.False(2))
        controller.UpdateTime((__int64)(elapsed * 1000000.0f));
}
}

namespace NRadEngine {
void CAnimationFeature::OnSimulationAfter(float elapsed) {
    CAllocatorSelect ms_(&model->Allocator());
    controller.FinalizeUpdateTime();
    controller.UpdateDeltaTransform(1);
    if (controller.RequiresPoseUpdate()) UpdatePose(0x1f, nullptr, nullptr, nullptr);
}
}

namespace NRadEngine {
int CAnimationFeature::SetIKChain(SPlayAnimSpec &spec)
{
    spec.scene = &model->Scene();
    return controller.SetIKChain(spec);
}
}
namespace NRadEngine {
int CAnimationFeature::PlayAnim(CSymbol64 anim, CSymbol64 animset) {
    SPlayAnimSpec spec;
    spec.name = anim;
    spec.animset = animset;
    return PlayAnim(spec);
}
}

namespace NRadEngine {
int CAnimationFeature::PlayAnim(SPlayAnimSpec & spec) {
    spec.scene = &model->Scene();
    return controller.PlayAnim(spec);
}
}
namespace NRadEngine {
void CAnimationFeature::CompletePoseCallback(const CAnimPose &posedata, SPerAnimTypeTRS<CAnimPoseFlags> &valids, void *data1, unsigned __int64 data2) {
    ((CAnimationFeature *)data1)->CompletePose(data2);
}
}

namespace NRadEngine {
void CAnimationFeature::CompletePose(unsigned __int64 flags)
{
    if ((flags & 4) && model->Attachments())
        model->Attachments()->UpdateAttachments();
    if ((flags & 8) && model->Skinning())
        model->Skinning()->ApplyPhysics();
    if (flags & 0x10)
        UpdateBounds();
}
}

namespace NRadEngine {
void CAnimationFeature::UpdatePose(unsigned __int64 flags, const CAnimSampleMask *mask, TTaskGroup *taskgroup, TTaskGroup *syncgroup)
{
    if (flags & 3) {
        SAnimUpdatePoseContext context;
        context.options.taskgroup = taskgroup;
        context.options.syncgroup = syncgroup;
        context.options.mask = mask;
        context.completecb = &CompletePoseCallback;
        context.cbdata1 = this;
        context.cbdata2 = flags;
        if (flags & 1)
            context.flags |= 1;
        if (flags & 2)
            context.flags |= 2;
        if (flags & 0x20)
            context.flags |= 4;
        controller.UpdatePose(context);
    } else {
        CompletePose(flags);
    }
}
}
