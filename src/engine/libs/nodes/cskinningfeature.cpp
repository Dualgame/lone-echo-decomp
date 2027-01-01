#include "nodes/cskinningfeature.h"
#include "gs/compute/cgcomputeanimation.h"
#include "numerics/c34matrix.h"
#include "numerics/ctransf.h"
#include "animation/data/animtypes.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/nodes/cphysicsfeature.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/gs/cgmeshlistresource.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/gs/data/cgrenderparams.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/gs/cgmaterialresource.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/multicore/ctaskkernel.h"
namespace NRadEngine {
inline CGLightInstance &CGScene::LightInstance(unsigned __int64 i) { return lightinstances[i]; }
inline const CGMaterialResource *CGMaterial::Resource() const { return static_cast<const CGMaterialResource *>(resource); }
}

namespace NRadEngine {
template <class T>
void FindDeltaFromBindPose(const T *__restrict bindposeinv, const T *__restrict pose, SBoneTransf *__restrict deltaposematrices, unsigned __int64 numbones) {
    for (unsigned __int64 i = 0; i < numbones; ++i) {
        C34Matrix mat(bindposeinv[i]);
        mat = mat * C34Matrix(pose[i]);
        deltaposematrices[i].a0 = mat.a0;
        deltaposematrices[i].a1 = mat.b0;
        deltaposematrices[i].a2 = mat.c0;
        deltaposematrices[i].a3 = mat.d0;
        deltaposematrices[i].b0 = mat.a1;
        deltaposematrices[i].b1 = mat.b1;
        deltaposematrices[i].b2 = mat.c1;
        deltaposematrices[i].b3 = mat.d1;
        deltaposematrices[i].c0 = mat.a2;
        deltaposematrices[i].c1 = mat.b2;
        deltaposematrices[i].c2 = mat.c2;
        deltaposematrices[i].c3 = mat.d2;
    }
}

}

namespace NRadEngine {
}

namespace NRadEngine {
void CSkinningFeature::UpdateDeltaBindPose() {
    CAnimationFeature *animation = model->Animation();
    CAnimController &controller = animation->Controller();
    const CSkeletonData &skel = animation->Skeleton();
    const CAnimPose &pose = controller.CurrentPose();
    SBoneTransf *skinpose = (SBoneTransf *)skinning.Get();
    if (skel.NonUniformJointScale()) {
        const unsigned __int64 count = pose.CountUsage(eJointTransformNU);
        const CTransfQS *bindposeinv = (const CTransfQS *)skel.InverseObjectJoints().Get();
        const CTransfQS *currpose = pose.TransformNUUsage(eJointTransformNU);
        FindDeltaFromBindPose(bindposeinv, currpose, skinpose, count);
    } else {
        const unsigned __int64 count = pose.CountUsage(eJointTransform);
        const CTransfQ *bindposeinv = (const CTransfQ *)skel.InverseObjectJoints().Get();
        const CTransfQ *currpose = pose.TransformUsage(eJointTransform);
        FindDeltaFromBindPose(bindposeinv, currpose, skinpose, count);
        CPhysicsFeature *physics = model->Physics();
        if (CPhSkeleton *phskel = physics ? physics->Skeleton().ResolveSkeleton() : 0) {
            if (!controller.GetRootEvaluator() && !controller.GetRootIKEvaluator()) {
                CPhZone *z = physics->Resource().Zone().ResolveZone();
                RAD_ASSERT(z != 0);
                C34Matrix mat = model->FlattenedWorldTransform();
                mat = z->Transf() * mat.Inverse();
                for (unsigned __int64 i = 0; i < animcount; ++i) {
                    CPhJoint &joint = phskel->Joints()[i];
                    if (joint.Simulates()) {
                        CTransfQ del = joint.SkinDelta();
                        C34Matrix jmat = C34Matrix(del) * mat;
                        SBoneTransf &bone = skinpose[i];
                        bone.a0 = jmat.a0;
                        bone.a1 = jmat.b0;
                        bone.a2 = jmat.c0;
                        bone.a3 = jmat.d0;
                        bone.b0 = jmat.a1;
                        bone.b1 = jmat.b1;
                        bone.b2 = jmat.c1;
                        bone.b3 = jmat.d1;
                        bone.c0 = jmat.a2;
                        bone.c1 = jmat.b2;
                        bone.c2 = jmat.c2;
                        bone.c3 = jmat.d2;
                    }
                }
            }
        }
    }
}
}

namespace NRadEngine {
void CSkinningFeature::UpdateSkinning() {
    if (model->Animation() && flags.True(8))
        UpdateDeltaBindPose();
    CPhysicsFeature *physics = model->Physics();
    if (physics && physcount > 0) {
        CPhysicsResourceInstance &resource = physics->Resource();
        C4Vector *const skinned = (C4Vector *)skinning.GetString();
        CPhZone *zone = resource.Zone().ResolveZone();
        const CTable<CPhTarget> &bodies = resource.Bodies();
        C34Matrix trans = phtransform.Inverse();
        trans = zone->Transf() * trans;
        for (unsigned __int64 i = 0, iused = bodies.Used(); i < iused; ++i) {
            CPhBody *body = bodies[i].ResolveBody();
            if (body)
                body->UpdateSkinningInfo(skinned, trans);
        }
    }
    for (unsigned __int64 i = 0; i < bonecount; ++i) {
        C33Matrix transform;
        transform.Row0() = skinning[i * 3 + 0].To3D();
        transform.Row1() = skinning[i * 3 + 1].To3D();
        transform.Row2() = skinning[i * 3 + 2].To3D();
        const float det = transform.Determinant();
        if (CMath::FuzzyCmpNE(det, 0.0f, 4.76837158e-07f))
            transform = transform.Inverse(det);
        else
            transform = transform.Transpose();
        invvects[i * 3 + 0] = transform.Col0();
        invvects[i * 3 + 1] = transform.Col1();
        invvects[i * 3 + 2] = transform.Col2();
    }
}
}

namespace NRadEngine {
void CSkinningFeature::UpdateBlendShapes() {
    RAD_ASSERT(flags.True(0x20));
    RAD_ASSERT(model->Animation());
    const CAnimPose &pose = model->Animation()->Controller().CurrentPose();
    CTableXT<CGMesh> &meshes = model->Scene().Meshes();
    unsigned __int64 targetctr = 0;
    for (unsigned __int64 i = 0, iused = meshes.Used(); i < iused; ++i) {
        CGMesh &mesh = meshes[i];
        unsigned __int64 numblendshapes = mesh.NumBlendShapes();
        if (flags.True(0x20) && numblendshapes > 0) {
            RAD_ASSERT(mesh.HasBlendShapeWeights());
            RAD_ASSERT(targetctr + numblendshapes <= pose.CountUsage(eBlendShapeWeight));
            const float *poseweights = pose.RealUsage(eBlendShapeWeight) + targetctr;
            CTable<float> &weights = mesh.BlendShapeWeights();
            for (unsigned __int64 j = 0; j < numblendshapes; ++j)
                weights[j] = poseweights[j];
            targetctr += numblendshapes;
        }
    }
}
}

namespace NRadEngine {
void CSkinningFeature::UpdateMaterials() {
    RAD_ASSERT(flags.True(0x40));
    RAD_ASSERT(model->Animation());
    const CAnimPose &pose = model->Animation()->Controller().CurrentPose();
    CTableXT<CGMaterial> &materials = model->Scene().Materials();
    const float *propreals = pose.RealUsage(eMaterialReal);
    RAD_ASSERT(pose.CountUsage(eMaterialReal) == materialprops.Used());
    for (unsigned __int64 i = 0, iused = materialprops.Used(); i < iused; ++i) {
        const SMaterialPropertyData &data = materialprops[i];
        unsigned __int64 matpropsize = 0;
        char *matprops = (char *)materials[data.matidx].GetMaterialProperties(0, matpropsize);
        RAD_ASSERT(data.offset + sizeof(float) <= matpropsize);
        *(float *)(matprops + data.offset) = propreals[i];
    }
}
}

namespace NRadEngine {
void CSkinningFeature::UpdateWeightedMasks() {
    RAD_ASSERT(flags.True(0x80));
    RAD_ASSERT(model->Animation());
    const CAnimPose &pose = model->Animation()->Controller().CurrentPose();
    const float *animweights = pose.RealUsage(eMaterialMaskWeight);
    const unsigned __int64 numanimweights = pose.CountUsage(eMaterialMaskWeight);
    CGlobal<CGComputeAnimation> compute(0);
    unsigned __int64 counter = 0;
    for (unsigned __int64 i = 0, iused = weightedmasks.Used(); i < iused; ++i) {
        SComputeWeightedMaskData &data = weightedmasks[i];
        CTable<float> &weights = data.weights;
        CTable<float> &prevweights = data.prevweights;
        unsigned int needsupdate = 0;
        for (unsigned __int64 w = 0, wused = weights.Used(); w < wused; ++w) {
            RAD_ASSERT(counter < numanimweights);
            weights[w] = animweights[counter];
            needsupdate = needsupdate || weights[w] != prevweights[w];
            ++counter;
        }
        if (!needsupdate)
            continue;
        if (!data.IsActive()) {
            if (data.Activate()) {
                const CTable<SSkeletonWeightedMaskProperty> &properties = pose.Skeleton().WeightedMaskProperties();
                for (unsigned __int64 j = 0, jused = properties.Used(); j < jused; ++j) {
                    if (properties[j].weightedmaskidx == i)
                        OverrideWeightedMaskProperty(j);
                }
                ++activeweightedmasks;
            } else {
                static CTimer logtimer;
                if (logtimer.DeltaSeconds() > 5) {
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failure to allocate %u x %u weighted mask for asset '%s', try bumping kWeightedMaskPoolSizeXXX.", data.width, data.height, model->AssetName().String()); } while (0);
                    logtimer.RememberSeconds();
                }
            }
        }
        if (data.IsActive()) {
            if (compute->Register(weightedmasks.GetEntry(i))) {
                for (unsigned __int64 w = 0, wused = data.weights.Used(); w < wused; ++w)
                    prevweights[w] = weights[w];
            } else {
                static CTimer logtimer;
                if (logtimer.DeltaSeconds() > 1) {
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failure to register weighted mask, max limit per frame reached, try bumping kWeightedMaskMaxRegistered."); } while (0);
                    logtimer.RememberSeconds();
                }
            }
        }
    }
    RAD_ASSERT(counter == numanimweights);
}
}

namespace NRadEngine {
void CSkinningFeature::UpdateLights() {
    RAD_ASSERT(flags.True(0x200));
    RAD_ASSERT(model->Animation());
    const CAnimPose &pose = model->Animation()->Controller().CurrentPose();
    const unsigned __int64 numlights = pose.CountUsage(eLightIntensity);
    CGScene &scene = model->Scene();
    RAD_ASSERT(numlights == scene.NumLights());
    const float *intensities = pose.RealUsage(eLightIntensity);
    for (unsigned __int64 i = 0; i < numlights; ++i) {
        CGLightInstance &light = scene.LightInstance(i);
        light.ApplyIntensityMultiplier(intensities[i]);
    }
}
}

namespace NRadEngine {
void CSkinningFeature::UpdatePhysics() {
    RAD_ASSERT(flags.True(0x400));
    RAD_ASSERT(model->Animation());
    RAD_ASSERT(model->Physics());
    const CAnimPose &pose = model->Animation()->Controller().CurrentPose();
    const CSkeletonData &skeleton = model->Animation()->Skeleton();
    CPhysicsResourceInstance &physics = model->Physics()->Resource();
    RAD_ASSERT(physics.Bodies().Used() > 0);
    CThreadData<CStackAllocator, 0> salloc;
    const unsigned __int64 memsize = physics.Bodies().Used() * sizeof(CPhBody *);
    CPhBody **bodiestoupdate = (CPhBody **)salloc->DirectAlloc(memsize, 0);
    unsigned __int64 numbodiestoupdate = 0;
    const unsigned __int64 numskinclusters = pose.CountUsage(ePhysicsSkinCluster);
    const float *skinclusters = pose.RealUsage(ePhysicsSkinCluster);
    RAD_ASSERT(skeleton.SkinClusters().Used() == numskinclusters);
    unsigned __int64 clusterctr = 0;
    for (unsigned __int64 i = 0; i < numskinclusters; ++i) {
        const SSkeletonPhysicsCluster &cluster = skeleton.SkinClusters()[i];
        CPhBody *body = physics.Bodies()[cluster.bodyidx].ResolveBody();
        RAD_ASSERT(body != 0);
        unsigned int changed = body->UpdateSkinRadiusModifierByIndex(cluster.clusteridx, skinclusters[clusterctr]);
        if (changed) {
            unsigned int found = 0;
            for (unsigned __int64 j = 0; j < numbodiestoupdate; ++j) {
                if (bodiestoupdate[j] == body) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                bodiestoupdate[numbodiestoupdate] = body;
                ++numbodiestoupdate;
            }
        }
        ++clusterctr;
    }
    for (unsigned __int64 i = 0; i < numbodiestoupdate; ++i)
        bodiestoupdate[i]->UpdateSkinAttrs();
    salloc->DirectFree((const char *)bodiestoupdate, 0);
}
}

namespace NRadEngine {
void CSkinningFeature::OverrideWeightedMaskProperty(unsigned __int64 index) {
    const CSkeletonData &skeleton = static_cast<const CAnimationFeature *>(model->Animation())->Skeleton();
    RAD_ASSERT(index < skeleton.WeightedMaskProperties().Used());
    const SSkeletonWeightedMaskProperty &prop = skeleton.WeightedMaskProperties()[index];
    CTableXT<CGDrawDataSet> &dd = model->Scene().Meshes()[prop.meshidx].DrawDataSets();
    SComputeWeightedMaskData &data = weightedmasks[prop.weightedmaskidx];
    CGDrawDataSet &draw = dd[prop.primsetidx];
    draw.OverrideTexture(prop.textureinput, (EShaderType)4, data.TargetTexture());
    const CGMeshListData &meshlistdata = model->Scene().MeshList().Resource()->Data();
    const CTable<CGRenderParams> &renderparams = meshlistdata.renderparams;
    const CTable<unsigned int> &lodchildindices = meshlistdata.lodchildindices;
    const unsigned __int64 rpstart = meshlistdata.meshes[prop.meshidx].renderparamidx;
    const unsigned __int64 lodstart = renderparams[rpstart + prop.primsetidx].lodchildrenstart;
    const unsigned __int64 lodcount = renderparams[rpstart + prop.primsetidx].lodchildrencount;
    for (unsigned __int64 j = lodstart, jused = lodstart + lodcount; j < jused; ++j) {
        CGDrawDataSet &loddraw = dd[lodchildindices[j]];
        loddraw.OverrideTexture(prop.textureinput, (EShaderType)4, data.TargetTexture());
    }
}
}

namespace NRadEngine {
int CSkinningFeature::InitializeWeightedMaskMaterials() {
    const CSkeletonData &skeleton = static_cast<const CAnimationFeature *>(model->Animation())->Skeleton();
    const unsigned __int64 numprops = skeleton.WeightedMaskProperties().Used();
    for (unsigned __int64 i = 0; i < numprops; ++i)
        OverrideWeightedMaskProperty(i);
    return 0;
}
}

namespace NRadEngine {
int CSkinningFeature::InitializeMaterials() {
    RAD_ASSERT(model);
    RAD_ASSERT(model->Loaded());
    RAD_ASSERT(model->Animation());
    const CGScene &scene = model->Scene();
    const CGMeshListResource &meshlist = *scene.MeshList().Resource();
    const CSkeletonData &skel = model->Animation()->Skeleton();
    const CTableXT<CGMaterial> &materials = scene.Materials();
    SGMeshRuntimeData meshdata;
    unsigned __int64 meshdataidx = (unsigned __int64)-1;
    const unsigned __int64 nummatprops = skel.MaterialProperties().Used();
    materialprops.Grow((const SMaterialPropertyData *)0, nummatprops);
    for (unsigned __int64 i = 0; i < nummatprops; ++i) {
        const SSkeletonMaterialProperty &prop = skel.MaterialProperties()[i];
        if (meshdataidx != prop.meshidx) {
            meshlist.GetMeshRuntimeData(prop.meshidx, meshdata);
            meshdataidx = prop.meshidx;
        }
        const CGRenderParams &renderparam = meshdata.renderparams[prop.primsetidx];
        const unsigned int matidx = renderparam.materialidx;
        const CMap<CSymbol64, unsigned int> &offsets = materials[matidx].GetMaterialPropertyOffsetMap(0);
        const unsigned __int64 idx = offsets.FindKey(prop.name);
        if (idx == (unsigned __int64)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cskinningfeature.cpp", 536, RAD_SYM("RAD:CODE ERROR"), "Could not find offset for property %s in material %s", prop.name.String(), materials[matidx].Resource()->Name().String());
        materialprops[i].matidx = matidx;
        materialprops[i].offset = offsets.GetValue(idx);
        materialprops[i].channeltype = prop.channeltype;
        materialprops[i].channelidx = prop.channelidx;
    }
    const unsigned __int64 nummasks = skel.WeightedMasks().Used();
    weightedmasks.Reserve(nummasks);
    meshdataidx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < nummasks; ++i) {
        const SSkeletonWeightedMask &mask = skel.WeightedMasks()[i];
        weightedmasks.Grow();
        SComputeWeightedMaskData &data = weightedmasks.GetLast();
        RAD_RETURN_ON_ERROR(data.Initialize(mask.count, mask.textureasset, mask.tmul, mask.tadd));
    }
    RAD_RETURN_ON_ERROR(InitializeWeightedMaskMaterials());
    return 0;
}
}

namespace NRadEngine {

static const unsigned __int64 kUsagesRequiringSkinning[8] = { eJointTransform, eJointTransformNU, eBlendShapeWeight, eMaterialReal,
                                                               eMaterialMaskWeight, eSimpleReal, eLightIntensity, ePhysicsSkinCluster };

static unsigned int NeedsSkinning(CModel &model)
{
    if (!CGS::Initialized())
        return 0;
    const CAnimationFeature *animation = static_cast<const CModel &>(model).Animation();
    if (animation) {
        const CAnimPose &pose = animation->BindPose();
        for (unsigned __int64 i = 0; i < 8; ++i) {
            if (pose.CountUsage(kUsagesRequiringSkinning[i]) > 0)
                return 1;
        }
    }
    const CModel &cmodel = model;
    if (cmodel.Physics() && !cmodel.Scene().Data().SimplePhysics()) {
        unsigned __int64 joints = animation ? animation->JointCount() : 0;
        if (cmodel.Physics()->BoneCount() > joints)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CSkinningFeature::InstallIfRequired(CModel &model, const CModelLoadOptions &)
{
    if (NeedsSkinning(model)) {
        if (int erval = model.InstallFeature(eSkinningFeature, RAD_NEW(CSkinningFeature)))
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
CSkinningFeature::CSkinningFeature()
    : phtransform(1.0f, 0.0f, 0.0f,
                  0.0f, 1.0f, 0.0f,
                  0.0f, 0.0f, 1.0f,
                  0.0f, 0.0f, 0.0f)
    , activeweightedmasks(0) {}
}

namespace NRadEngine {
CSkinningFeature::~CSkinningFeature() {}
}

namespace NRadEngine {
int CSkinningFeature::InitializeHeartbeat(const CModelLoadOptions &options) {
    RAD_ASSERT(model);
    RAD_ASSERT(model->Loaded());
    CGScene &scene = model->Scene();
    CPhysicsFeature *physics = model->Physics();
    CAnimationFeature *animation = model->Animation();
    animcount = animation ? animation->JointCount() : 0;
    physcount = physics ? physics->BoneCount() - animcount : 0;
    bonecount = animcount + physcount;
    activeweightedmasks = 0;
    externtask = 0;
    RAD_ASSERT(animation || physics);
    RAD_ASSERT(!physics || physics->BoneCount() >= animcount);
    flags.SetTo(8, animcount > 0);
    flags.SetTo(0x10, physcount > 0);
    flags.SetTo(4, bonecount > 0);
    if (animation) {
        const CAnimPose &bindpose = animation->BindPose();
        flags.SetTo(0x20, bindpose.CountUsage(eBlendShapeWeight) > 0);
        flags.SetTo(0x40, bindpose.CountUsage(eMaterialReal) > 0);
        flags.SetTo(0x80, bindpose.CountUsage(eMaterialMaskWeight) > 0);
        flags.SetTo(0x100, bindpose.CountUsage(eSimpleReal) > 0);
        flags.SetTo(0x200, bindpose.CountUsage(eLightIntensity) > 0);
        if (model->Physics())
            flags.SetTo(0x400, bindpose.CountUsage(ePhysicsSkinCluster) > 0);
    }
    if (flags.True(4)) {
        skinning.Reset(bonecount * 3, 0);
        invvects.Reset(bonecount * 3, 0);
        for (unsigned __int64 i = 0; i < bonecount; ++i) {
            const unsigned __int64 idx = i * 3;
            skinning[idx].Set(1.0f, 0.0f, 0.0f, 0.0f);
            skinning[idx + 1].Set(0.0f, 1.0f, 0.0f, 0.0f);
            skinning[idx + 2].Set(0.0f, 0.0f, 1.0f, 0.0f);
            invvects[idx].Set(1.0f, 0.0f, 0.0f);
            invvects[idx + 1].Set(0.0f, 1.0f, 0.0f);
            invvects[idx + 2].Set(0.0f, 0.0f, 1.0f);
        }
        bonecache.Initialize((unsigned int)bonecount);
        scene.BindBoneCache(bonecache);
    }
    return CModelFeature::InitializeHeartbeat(options);
}
}

namespace NRadEngine {
::NRadEngine::TTaskGroup * CSkinningFeature::computebonecachegroup;
}

namespace NRadEngine {
void CSkinningFeature::OnSimulationAfter(float elapsed)
{
    if (flags.True(4)) {
        if (flags.True(0x10))
            phtransform = model->FlattenedWorldTransform();
        CGlobal<CTaskScheduler>::Instance()->AddTask(&Task_UpdateSkinning, this, 0, computebonecachegroup, externtask, (unsigned int)-1, (unsigned int)-1, (ETaskPriority)2, "Skinning", 0x800000ff);
    }
    if (flags.True(0x20))
        UpdateBlendShapes();
    if (flags.True(0x40))
        UpdateMaterials();
    if (flags.True(0x80))
        UpdateWeightedMasks();
    if (flags.True(0x200))
        UpdateLights();
}
}

namespace NRadEngine {
void CSkinningFeature::InitializeTaskGroup()
{
    if (CGlobal<CTaskScheduler>::Instance())
        computebonecachegroup = CGlobal<CTaskScheduler>::Instance()->AddGroup();
}
}

namespace NRadEngine {
void CSkinningFeature::ShutdownTaskGroup()
{
    if (CGlobal<CTaskScheduler>::Instance())
        CGlobal<CTaskScheduler>::Instance()->RemoveGroup(computebonecachegroup);
}
}

namespace NRadEngine {
int CSkinningFeature::PostInitialize()
{
    if (flags.True(0xc0))
        RAD_RETURN_ON_ERROR(InitializeMaterials());
    return 0;
}
}

namespace NRadEngine {
int CSkinningFeature::Shutdown()
{
    materialprops.RemoveAll();
    for (unsigned __int64 i = 0, iused = weightedmasks.Used(); i < iused; ++i) {
        RAD_RETURN_ON_ERROR(weightedmasks[i].Shutdown());
    }
    weightedmasks.RemoveAll();
    if (flags.True(4))
        bonecache.Shutdown();
    skinning.RemoveAll();
    invvects.RemoveAll();
    bonecount = 0;
    physcount = 0;
    animcount = 0;
    flags = 0;
    return 0;
}
}

namespace NRadEngine {
void CSkinningFeature::Task_UpdateSkinning(CTaskKernel &, const STask &task) { static_cast<CSkinningFeature *>(task.mem)->UpdateSkinning(); }
}

namespace NRadEngine {
void CSkinningFeature::UpdateBoneCache()
{
    bonecache.Update(skinning.Get(), invvects.Get());
}
}

namespace NRadEngine {
void CSkinningFeature::ApplyPhysics()
{
    if (flags.True(0x400))
        UpdatePhysics();
}
}
