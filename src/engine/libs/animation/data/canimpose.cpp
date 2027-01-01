#include "animation/data/canimpose.h"
#include "animation/canimphysics.h"

#include "animation/data/skeletontypes.h"
#include "essentials/callocator.h"
#include "engine/libs/animation/canimposestack.h"

namespace NRadEngine {
void CAnimPose::AllocateAndInitialize(CAllocator &allocator, const CSkeletonData &skel)
{
    skeleton = &skel;
    data.space = skel.bindpose.space;
    unsigned __int64 count = skel.bindpose.reals.Used();
    if (count) {
        data.reals.SetExternalFixed(allocator.Alloc(count * sizeof(float)), count);
        data.reals.SetUsed(count, 0);
    }
    count = skel.bindpose.transforms.Used();
    if (count) {
        data.transforms.SetExternalFixed(allocator.Alloc(count * sizeof(CTransfQ)), count);
        data.transforms.SetUsed(count, 0);
    }
    count = skel.bindpose.transformsnu.Used();
    if (count) {
        data.transformsnu.SetExternalFixed(allocator.Alloc(count * sizeof(CTransfQS)), count);
        data.transformsnu.SetUsed(count, 0);
    }
    count = skel.bindpose.symbols.Used();
    if (count) {
        data.symbols.SetExternalFixed(allocator.Alloc(count * sizeof(CSymbol64)), count);
        data.symbols.SetUsed(count, 0);
    }
}
}

namespace NRadEngine {
void CAnimPose::Free(CAllocator &allocator) {
    if (data.reals.Used() > 0)
        allocator.Free(data.reals.Get());
    if (data.transforms.Used() > 0)
        allocator.Free(data.transforms.Get());
    if (data.transformsnu.Used() > 0)
        allocator.Free(data.transformsnu.Get());
    if (data.symbols.Used() > 0)
        allocator.Free(data.symbols.Get());
}
}

namespace NRadEngine {
void CAnimPose::InitializeAsBindPose(const CSkeletonData &skel) {
    skeleton = &skel;
    data.space = skel.bindpose.space;
    data.reals.SetExternalReadOnly(skel.bindpose.reals.Get(), skel.bindpose.reals.Used());
    data.reals.iused = skel.bindpose.reals.Used();
    data.transforms.SetExternalReadOnly(skel.bindpose.transforms.Get(), skel.bindpose.transforms.Used());
    data.transforms.iused = skel.bindpose.transforms.Used();
    data.transformsnu.SetExternalReadOnly(skel.bindpose.transformsnu.Get(), skel.bindpose.transformsnu.Used());
    data.transformsnu.iused = skel.bindpose.transformsnu.Used();
    data.symbols.SetExternalReadOnly(skel.bindpose.symbols.Get(), skel.bindpose.symbols.Used());
    data.symbols.iused = skel.bindpose.symbols.Used();
}
}

namespace NRadEngine {
void CAnimPose::Copy(const SAnimPoseData &posedata) {
    data.space = posedata.space;
    data.reals.Copy(posedata.reals);
    data.transforms.Copy(posedata.transforms);
    data.transformsnu.Copy(posedata.transformsnu);
    data.symbols.Copy(posedata.symbols);
}
}

namespace NRadEngine {
void CAnimPose::Copy(const CAnimPose &a0) { Copy(a0.data); }
}

namespace NRadEngine {
void CAnimPose::Transfer(CAnimPose &other)
{
    skeleton = other.skeleton;
    data.space = other.data.space;
    data.reals.Transfer(other.data.reals);
    data.transforms.Transfer(other.data.transforms);
    data.transformsnu.Transfer(other.data.transformsnu);
    data.symbols.Transfer(other.data.symbols);
}
}

namespace NRadEngine {
void CAnimPose::ToSpace(EJointPoseSpace newspace)
{
    if (data.space == newspace)
        return;
    data.space = newspace;
    if (skeleton->NonUniformJointScale()) {
        unsigned __int64 count = CountUsage(eJointTransformNU);
        if (count > 0) {
            CTransfQS *transforms = TransformNUUsage(eJointTransformNU);
            if (data.space == eJointPoseJointSpace)
                ToJointSpace(transforms, *skeleton);
            else
                ToObjectSpace(transforms, *skeleton);
        }
    } else {
        unsigned __int64 count = CountUsage(eJointTransform);
        if (count > 0) {
            CTransfQ *transforms = TransformUsage(eJointTransform);
            if (data.space == eJointPoseJointSpace)
                ToJointSpace(transforms, *skeleton);
            else
                ToObjectSpace(transforms, *skeleton);
        }
    }
}
}

namespace NRadEngine {
CTempAnimPose::~CTempAnimPose() {
    Free(*CThreadData<CStackAllocator, 0>::Instance());
}
}

namespace NRadEngine {
void CTempAnimPose::Initialize(const CSkeletonData &skel)
{
    AllocateAndInitialize(*CThreadData<CStackAllocator, 0>::Instance(), skel);
}
CPersistentAnimPose::CPersistentAnimPose() : allocator(0)
{
}
}

namespace NRadEngine {
NRadEngine::CPersistentAnimPose::~CPersistentAnimPose()
{
    if (allocator)
        Free(*allocator);
}
}

namespace NRadEngine {
void CPersistentAnimPose::Initialize(const CSkeletonData &skel) {
    allocator = &CMemoryContext::Current();
    AllocateAndInitialize(*allocator, skel);
}
}

namespace NRadEngine {
void CPersistentAnimPose::Transfer(CPersistentAnimPose &other)
{
    CAnimPose::Transfer(other);
    allocator = other.allocator;
}
}
