#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhSkeleton::type_ = RAD_SYM("physics|cphskeleton");
}

#include "engine/libs/physics/cphskeleton.h"
#include <stddef.h>
#include "physics/cphjoint.h"
#include "physics/cphskeleton.h"
#include "animation/data/canimpose.h"
#include "containers/cstackallocator.h"
#include "numerics/cgeomath.h"
#include "physics/cphbody.h"
#include "physics/cphzone.h"
#include "threading/cthreaddata.h"
namespace NRadEngine { class CPhJoint; }
namespace NRadEngine {
struct SPhJointStartFrameTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointStartFrameTask) == 8, "sizeof NRadEngine::SPhJointStartFrameTask");
static_assert(offsetof(::NRadEngine::SPhJointStartFrameTask, j) == 0, "offsetof NRadEngine::SPhJointStartFrameTask::j");
namespace NRadEngine {
struct SPhJointPoseTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointPoseTask) == 8, "sizeof NRadEngine::SPhJointPoseTask");
static_assert(offsetof(::NRadEngine::SPhJointPoseTask, j) == 0, "offsetof NRadEngine::SPhJointPoseTask::j");
namespace NRadEngine {
struct SPhJointRigidTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointRigidTask) == 8, "sizeof NRadEngine::SPhJointRigidTask");
static_assert(offsetof(::NRadEngine::SPhJointRigidTask, j) == 0, "offsetof NRadEngine::SPhJointRigidTask::j");
namespace NRadEngine {
struct SPhJointCOMTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointCOMTask) == 8, "sizeof NRadEngine::SPhJointCOMTask");
static_assert(offsetof(::NRadEngine::SPhJointCOMTask, j) == 0, "offsetof NRadEngine::SPhJointCOMTask::j");
namespace NRadEngine {
struct SPhJointProjectTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointProjectTask) == 8, "sizeof NRadEngine::SPhJointProjectTask");
static_assert(offsetof(::NRadEngine::SPhJointProjectTask, j) == 0, "offsetof NRadEngine::SPhJointProjectTask::j");
namespace NRadEngine {
struct SPhJointProjectChildrenTaskOdd {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointProjectChildrenTaskOdd) == 8, "sizeof NRadEngine::SPhJointProjectChildrenTaskOdd");
static_assert(offsetof(::NRadEngine::SPhJointProjectChildrenTaskOdd, j) == 0, "offsetof NRadEngine::SPhJointProjectChildrenTaskOdd::j");
namespace NRadEngine {
struct SPhJointProjectChildrenTaskEven {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointProjectChildrenTaskEven) == 8, "sizeof NRadEngine::SPhJointProjectChildrenTaskEven");
static_assert(offsetof(::NRadEngine::SPhJointProjectChildrenTaskEven, j) == 0, "offsetof NRadEngine::SPhJointProjectChildrenTaskEven::j");
namespace NRadEngine {
struct SPhJointFinalizeTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointFinalizeTask) == 8, "sizeof NRadEngine::SPhJointFinalizeTask");
static_assert(offsetof(::NRadEngine::SPhJointFinalizeTask, j) == 0, "offsetof NRadEngine::SPhJointFinalizeTask::j");
namespace NRadEngine {
struct SPhJointApplyToBodiesTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointApplyToBodiesTask) == 8, "sizeof NRadEngine::SPhJointApplyToBodiesTask");
static_assert(offsetof(::NRadEngine::SPhJointApplyToBodiesTask, j) == 0, "offsetof NRadEngine::SPhJointApplyToBodiesTask::j");
namespace NRadEngine {
struct SPhJointSoftSkinTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointSoftSkinTask) == 8, "sizeof NRadEngine::SPhJointSoftSkinTask");
static_assert(offsetof(::NRadEngine::SPhJointSoftSkinTask, j) == 0, "offsetof NRadEngine::SPhJointSoftSkinTask::j");
namespace NRadEngine {
struct SPhJointSkinningTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointSkinningTask) == 8, "sizeof NRadEngine::SPhJointSkinningTask");
static_assert(offsetof(::NRadEngine::SPhJointSkinningTask, j) == 0, "offsetof NRadEngine::SPhJointSkinningTask::j");
namespace NRadEngine {
struct SPhJointSkinningBlendTask {
public:
    ::NRadEngine::CPhJoint * j;
    void Main();
    static unsigned int Condition(const ::NRadEngine::CPhJoint &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointSkinningBlendTask) == 8, "sizeof NRadEngine::SPhJointSkinningBlendTask");
static_assert(offsetof(::NRadEngine::SPhJointSkinningBlendTask, j) == 0, "offsetof NRadEngine::SPhJointSkinningBlendTask::j");

#include "multicore/ctaskscheduler.h"
#include "physics/cphid.h"
#include "animation/data/skeletontypes.h"
#include "numerics/c34matrix.h"
#include "numerics/cmath.h"
#include "multicore/ctaskkernel.h"

namespace NRadEngine {
void CPhSkeleton::Translate_(const C3Vector &offset)
{
    const unsigned __int64 used = joints.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        joints[i].Translate_(offset);
        xforms[i].Row3() += offset;
        pforms[i].Row3() += offset;
    }
}
}

namespace NRadEngine {
CPhSkeleton::CPhSkeleton(CSymbol64 type) : CPhItem(type), flags(0), iters(1), lod(1.0f), taskcount(0), skincom(0.0f), group(0) {}
}

namespace NRadEngine {
void CPhSkeleton::Setup(const SPhSkeletonData &data_, const CTable<CPhTarget> &bodies_, const CTransfQ &xform) {
    SetSimulates(data_.type != 1);
    SetMasked(0);
    SetResolveSoft(0);
    SetResolveAveraged(0);
    SetDetachDrivers(1);
    SetIters(1);
    data = data_;
    bodies = bodies_;
    const unsigned __int64 used = data.joints.Used();
    joints.Reset(used, 0);
    for (unsigned __int64 i = 0; i < used; ++i) {
        const unsigned __int64 idx = data.updateorder[i];
        CMemory::Construct<CPhJoint>(&joints[idx]);
        const SPhJointData &jd = data.joints[idx];
        CPhTarget driver;
        if (jd.driveridx != 0xffffffff)
            driver = bodies[jd.driveridx];
        joints[idx].Setup(&jd, self, (unsigned int)idx, driver, jd.parentidx != SPhJointData::kNone && jd.parentidx != SPhJointData::kWorld ? &joints[jd.parentidx] : 0, xform);
        if (driver.ResolveBody())
            flags.Set(0x80);
        if (joints[idx].SoftSkinned())
            SetResolveAveraged(1);
    }
    for (unsigned __int64 i = 0; i < data.clusters.Used(); ++i) {
        const SPhClusterData &cluster = data.clusters[i];
        CPhBody *b = bodies[cluster.bodyidx].ResolveBody();
        if (b) {
            if (data.type == 1)
                b->SetSkeleton(self);
            if (!b->EffectBody() && !b->EarlyFailure())
                b->IncrConstraints(Target());
        }
    }
    xforms.Reset(used, 0);
    pforms.Reset(used, 0);
    deltas.Reset(used, 0);
    sforms.Reset(used, 0);
    flags.Clear(0x8000);
    flags.Clear(0x10000);
    flags.Set(0x40000);
    for (unsigned __int64 i = 0; i < used; ++i) {
        xforms[i] = INFINITY;
        pforms[i] = INFINITY;
        deltas[i] = 0.0f;
        sforms[i] = 0.0f;
        CPhJoint &j = joints[i];
        if (j.parent) {
            j.sibling = j.parent->child;
            j.parent->child = &j;
    }
    }
    StartFrame();
}
}
namespace NRadEngine {
template <class TASK, unsigned __int64 COUNT, void (CPhSkeleton::*CONTINUATION)()> struct SPhJointTaskSpawn {
    enum { eCount = COUNT, eArraySize = COUNT };
    CPhSkeleton *skel;
    unsigned short elems[eArraySize];

    void Main() {
        for (unsigned __int64 i = 0; i < eCount && elems[i] != 0xffff; ++i) {
            TASK task = {&skel->joints[elems[i]]};
            task.Main();
        }
        skel->CompleteTask<CONTINUATION>();
    }
};
}
namespace NRadEngine {
template <class TASK, unsigned __int64 COUNT, void (CPhSkeleton::*CONTINUATION)()>
void CPhSkeleton::MulticoreProcessJoints(const char *name) {
    SPhJointTaskSpawn<TASK, COUNT, CONTINUATION> task = {this};
    unsigned __int64 cur = 0;
    CSysThread::AtomicIncrementVariable32(&taskcount);
    for (unsigned __int64 i = 0; i < joints.Used(); ++i) {
        if (TASK::Condition(joints[i])) {
            task.elems[cur] = (unsigned short)i;
            ++cur;
            if (cur == COUNT) {
                if (cur < task.eArraySize)
                    task.elems[cur] = 0xffff;
                CSysThread::AtomicIncrementVariable32(&taskcount);
                PhRunTask(task, &group, name, eTaskPriorityNormal);
                cur = 0;
            }
        }
    }
    if (cur) {
        if (cur < task.eArraySize)
            task.elems[cur] = 0xffff;
        task.Main();
    } else {
        CompleteTask<CONTINUATION>();
    }
}
}
void NRadEngine::CPhSkeleton::AddField(const ::NRadEngine::CPhTarget &a0) { fields.Grow(a0); }

namespace NRadEngine {
void CPhSkeleton::Destruct_() {
    for (unsigned __int64 i = 0; i < data.clusters.Used(); ++i) {
        CPhBody *b = bodies[data.clusters[i].bodyidx].ResolveBody();
        if (b) {
            if (data.type == 1)
                b->SetSkeleton(CPhTarget());
            if (!b->EffectBody() && !b->EarlyFailure())
                b->DecrConstraints(Target());
        }
    }
    for (unsigned __int64 i = 0; i < joints.Used(); ++i)
        joints[i].Reset();
    data.Reset();
    bodies.Reset();
    fields.Reset();
    joints.Reset();
    xforms.Reset();
    pforms.Reset();
    deltas.Reset();
    sforms.Reset();
    CPhItem::Destruct_();
}
}

namespace NRadEngine {
void CPhSkeleton::ClearSkinnedFields() {
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i)
        joints[i].flags.Clear(0x40);
}
}

void NRadEngine::CPhSkeleton::SetPotentialField() { flags.Set(8192); }

namespace NRadEngine {

template <void (CPhSkeleton::*CONTINUATION)()> void CPhSkeleton::CompleteTask() {
    if (CSysThread::AtomicDecrementVariable32(&taskcount) == 1)
        (this->*CONTINUATION)();
}

inline void SPhJointStartFrameTask::Main() { j->StartFrame(); }
inline unsigned int SPhJointStartFrameTask::Condition(const CPhJoint &joint) { return joint.PotentialFull(); }
inline unsigned int SPhJointSoftSkinTask::Condition(const CPhJoint &joint) { return joint.SoftSkinned(); }

inline unsigned int SPhJointSkinningTask::Condition(const CPhJoint &joint) { return joint.PotentiallySkinned(); }
inline unsigned int SPhJointSkinningBlendTask::Condition(const CPhJoint &joint) { return joint.PotentiallySkinned(); }

inline void CPhSkeleton::EndTaskChain() {}
}

namespace NRadEngine {
void CPhSkeleton::StartFrame() {
    flags.Clear(0x45f84);
    MulticoreProcessJoints<SPhJointStartFrameTask, 4, &CPhSkeleton::StartFrameContinuation>("ph|joint|start");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::StartFrame]");
}
}

namespace NRadEngine {
void CPhSkeleton::EndFrame() {
    if (Simulates() && data.type == 1)
        flags.Set(0x80000);
    if (!Sleeping() && !FullAnim()) {
        ComputePose();
        FlattenPose();
    }
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i) {
        CPhJoint &j = joints[i];
        if (j.Enabled())
            j.EndFrame();
    }
}
}

void NRadEngine::CPhSkeleton::StartEffectFrame() { PrepareSkinning(); }

namespace NRadEngine {
void CPhSkeleton::WakeUp() {
    if (Active() && flags.True(0x40000)) {
        flags.Clear(0x40000);
        if (ItemZone().IsLocked()) {
            for (unsigned __int64 i = 0; i < joints.Used(); ++i)
                joints[i].flags.Clear(0x200);
            for (unsigned __int64 i = 0; i < data.clusters.Used(); ++i) {
                CPhBody *body = bodies[data.clusters[i].bodyidx].ResolveBody();
                if (body && body->Active() && body->Asleep())
                    body->WakeUp_(0);
            }
        } else {
            for (unsigned __int64 i = 0; i < data.clusters.Used(); ++i) {
                CPhBody *body = bodies[data.clusters[i].bodyidx].ResolveBody();
                if (body && body->Active() && body->Asleep())
                    body->ResetHysteresis(0);
            }
        }
    }
}
}

namespace NRadEngine {
inline void SPhJointPoseTask::Main() { j->ComputeFrame(CPhJoint::ePrepareConstraint); }
}

namespace NRadEngine {
inline unsigned int SPhJointPoseTask::Condition(const CPhJoint &joint) { return joint.Simulates(); }
}

namespace NRadEngine {
inline void SPhJointRigidTask::Main() { j->RigidShapeMatch(); }
}

namespace NRadEngine {
inline unsigned int SPhJointRigidTask::Condition(const CPhJoint &joint) { return joint.Simulates(); }
}

namespace NRadEngine {
inline void SPhJointCOMTask::Main() { j->ComputeCOM(CPhJoint::ePrepareConstraint); }
}

namespace NRadEngine {
inline unsigned int SPhJointCOMTask::Condition(const CPhJoint &joint) { return joint.Simulates(); }
}

namespace NRadEngine {
inline void CPhSkeleton::ComputePose() {
    RAD_ASSERT(FullAnim() == 0);
    MulticoreProcessJoints<SPhJointPoseTask, 8, &CPhSkeleton::EndTaskChain>("ph|joint|pose");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::ComputePose]");
}
}

namespace NRadEngine {
void CPhSkeleton::FlattenPose() {
    unsigned __int64 used = joints.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        CPhJoint &j = joints[data.updateorder[i]];
        j.ComputePose();
    }
}
}

namespace NRadEngine {
inline void SPhJointProjectTask::Main() { j->ProjectConstraint(CPhJoint::eProjectAveraged); }
}

namespace NRadEngine {
inline unsigned int SPhJointProjectTask::Condition(const CPhJoint &joint) { return joint.CanResolveWithParent(); }
}

namespace NRadEngine {
inline void SPhJointProjectChildrenTaskOdd::Main() {
    for (j = j->Child(); j; j = j->Sibling())
        if (j->CanResolveWithParent())
            j->ProjectConstraint(CPhJoint::eProjectImmediate);
}
}

namespace NRadEngine {
inline unsigned int SPhJointProjectChildrenTaskOdd::Condition(const CPhJoint &joint) { return joint.Child() && (joint.Depth() & 1); }
}

namespace NRadEngine {
inline void SPhJointProjectChildrenTaskEven::Main() {
    for (CPhJoint *c = j->Child(); c; c = c->Sibling())
        if (c->CanResolveWithParent())
            c->ProjectConstraint(CPhJoint::eProjectImmediate);
    if (j->Depth() == 0 && j->CanResolveWithParent())
        j->ProjectConstraint(CPhJoint::eProjectImmediate);
}
}

namespace NRadEngine {
inline unsigned int SPhJointProjectChildrenTaskEven::Condition(const CPhJoint &joint) {
    return (joint.Child() && !(joint.Depth() & 1)) || (joint.Depth() == 0 && joint.CanResolveWithParent());
}
}

namespace NRadEngine {
inline void SPhJointFinalizeTask::Main() { j->Finalize(); }
}

namespace NRadEngine {
inline unsigned int SPhJointFinalizeTask::Condition(const CPhJoint &joint) { return joint.Simulates(); }
}

namespace NRadEngine {
inline void SPhJointApplyToBodiesTask::Main() { j->ShapeMatch(j->World(), 1.0f); }
}

namespace NRadEngine {
inline unsigned int SPhJointApplyToBodiesTask::Condition(const CPhJoint &joint) {
    return joint.SkinnedFull() && (joint.HasResolved() || !joint.Simulates());
}
}

namespace NRadEngine {
void CPhSkeleton::ProjectPose()
{
    if (WillShapeMatch()) {
        MulticoreProcessJoints<SPhJointCOMTask, 8, &CPhSkeleton::EndTaskChain>("ph|joint|pose");
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::JointCOMs]");
        float mass = 0.0f;
        C3Vector com(0.0f);
        C3Vector comdef(0.0f);
        for (unsigned __int64 i = 0; i < joints.Used(); ++i) {
            const CPhJoint &joint = joints[i];
            if (joint.Simulates()) {
                mass += joint.mass;
                com += joint.com * joint.mass;
                comdef += joint.comrig * joint.mass;
            }
        }
        const float imass = 1.0f / mass;
        com *= imass;
        comdef *= imass;
        C34Matrix prep(0.0f);
        for (unsigned __int64 i = 0; i < joints.Used(); ++i) {
            const CPhJoint &joint = joints[i];
            if (joint.Simulates())
                CGeoMath::PrepareOrientation_(prep, joint.com - com, joint.comrig - comdef, joint.mass);
        }
        CGeoMath::SEigenBasis eigen;
        const CQuaternion orient = CGeoMath::FinalizeOrientation(prep, eigen);
        ToRotation_(orient, xform);
        xform.Row3() = com - comdef * xform.As33Matrix();
        MulticoreProcessJoints<SPhJointRigidTask, 8, &CPhSkeleton::EndTaskChain>("ph|joint|rigidshape");
    } else if (ResolveAveraged()) {
        MulticoreProcessJoints<SPhJointPoseTask, 8, &CPhSkeleton::ProjectAveraged>("ph|joint|pose");
    } else {
        MulticoreProcessJoints<SPhJointPoseTask, 8, &CPhSkeleton::ProjectOdd>("ph|joint|pose");
    }
}
}

namespace NRadEngine {
inline void CPhSkeleton::ProjectAveraged() { MulticoreProcessJoints<SPhJointProjectTask, 4, &CPhSkeleton::FinalizeAveraged>("ph|joint|proj"); }
}

namespace NRadEngine {
inline void CPhSkeleton::FinalizeAveraged() { MulticoreProcessJoints<SPhJointFinalizeTask, 4, &CPhSkeleton::NextIteration>("ph|joint|fin"); }
}

namespace NRadEngine {
inline void CPhSkeleton::ProjectEven() {
    MulticoreProcessJoints<SPhJointProjectChildrenTaskEven, 4, &CPhSkeleton::NextIteration>("ph|joint|even");
}
}

namespace NRadEngine {
inline void CPhSkeleton::ProjectOdd() {
    MulticoreProcessJoints<SPhJointProjectChildrenTaskOdd, 4, &CPhSkeleton::ProjectEven>("ph|joint|odd");
}
}

namespace NRadEngine {
void CPhSkeleton::NextIteration() {
    if (++iter_ == iters)
        MulticoreProcessJoints<SPhJointApplyToBodiesTask, 4, &CPhSkeleton::EndTaskChain>("ph|joint|apply");
    else if (flags.True(0x20))
        MulticoreProcessJoints<SPhJointProjectTask, 4, &CPhSkeleton::FinalizeAveraged>("ph|joint|proj");
    else
        MulticoreProcessJoints<SPhJointProjectChildrenTaskOdd, 4, &CPhSkeleton::ProjectEven>("ph|joint|odd");
}
}

namespace NRadEngine {
void CPhSkeleton::ProjectConstraints(float inviter)
{
    CPhZone &zone = ItemZone();
    if (data.type == 1) {
        for (unsigned __int64 bodyidx = 0; bodyidx < bodies.Used(); ++bodyidx) {
            CPhBody *body = bodies[bodyidx].ResolveBody();
            if (body && body->HasInternalConstraints() && body->Skeleton().ResolveSkeleton() == this && zone.BodyInRightSolver(*body)) {
                const unsigned __int64 iters = body->Iterations();
                const float iiter = 1.0f / iters;
                const float inviters = inviter * iiter;
                body->BeginSubstep(inviter);
                for (unsigned __int64 i = 0; i < iters; ++i)
                    body->ProjectInternalConstraints(inviters);
            }
        }
    }
    iter_ = 0;
    if (Simulates() && !FullAnim())
        ProjectPose();
    else
        MulticoreProcessJoints<SPhJointApplyToBodiesTask, 4, &CPhSkeleton::EndTaskChain>("ph|joint|apply");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::ProjectConstraints]");
}
}

namespace NRadEngine {
void CPhSkeleton::StartFrameContinuation()
{
    unsigned int allfullanim = 1;
    unsigned __int64 used = joints.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        CPhJoint & joint = joints[i];
        if (joint.flags.True(0x2))
            flags.Set(0x80, 0);
        if (joint.flags.True(0x4))
            flags.Set(0x100, 0);
        if (joint.flags.True(0x8))
            flags.Set(0x200, 0);
        if (joint.flags.True(0x10))
            flags.Set(0x400, 0);
        if (joint.flags.True(0x20))
            flags.Set(0x800, 0);
        if (joint.flags.True(0x40))
            flags.Set(0x1000, 0);
        if (joint.flags.True(0x100) && data.type == 1)
            flags.Set(0x4000, 0);
        if (joint.flags.True(0x800))
            flags.Set(0x4, 0);
        if (joint.flags.True(0x200))
            flags.Set(0x40000, 0);
        if (!joint.flags.True(0x80) && joint.flags.True(0x1))
            allfullanim = 0;
    }
    flags.SetTo(0x20000, !(flags.True(0x1) && flags.True(0x100) && !allfullanim), 0);
}
}

namespace NRadEngine {
inline void SPhJointSoftSkinTask::Main() { j->ApplySoftSkinCorrection(); }
}

namespace NRadEngine {
void CPhSkeleton::ApplySoftSkinCorrection() {
    MulticoreProcessJoints<SPhJointSoftSkinTask, 4, &CPhSkeleton::EndTaskChain>("ph|joint|skincorr");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::SoftSkinCorrection]");
}
}

namespace NRadEngine {
void SPhJointSkinningTask::Main() {
    const unsigned __int64 i = j->jointidx;
    CPhSkeleton *skel = j->skeltarg.ResolveSkeleton();
    C34Matrix &mat = skel->xforms[i];
    C34Matrix &prev = skel->pforms[i];
    j->SkinDelta().ToMatrix(mat);
    if (skel->HasSkinDeltas())
        skel->deltas[i] = mat - prev;
    C34Matrix invprev = prev.Transpose();
    invprev.Row3() = -prev.Row3() * invprev;
    prev = invprev;
}
}

namespace NRadEngine {
inline void SPhJointSkinningBlendTask::Main() {
    const unsigned int idx = j->jointidx;
    const unsigned int overrideidx = j->Data().overrideidx;
    CPhSkeleton *skel = j->skeltarg.ResolveSkeleton();
    const float pct = skel->LodPercent();
    C34Matrix &mat = skel->sforms[idx];
    if (overrideidx == 0xffffffff || pct == 0.0f)
        mat = skel->xforms[idx];
    else if (pct == 1.0f)
        mat = skel->xforms[overrideidx];
    else
        mat = CMath::Lerp(pct, skel->xforms[idx], skel->xforms[overrideidx]);
}
}

namespace NRadEngine {
inline void CPhSkeleton::BlendSkinning() { MulticoreProcessJoints<SPhJointSkinningBlendTask, 32, &CPhSkeleton::EndTaskChain>("ph|joint|skinblend"); }
}

namespace NRadEngine {
void CPhSkeleton::PrepareSkinning() {
    if (HasSkinning())
        flags.Set(0x10000);
    flags.Set(0x8000);
    pforms.Swap(xforms);
    MulticoreProcessJoints<SPhJointSkinningTask, 32, &CPhSkeleton::BlendSkinning>("ph|joint|prepskin");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[CPhSkeleton::PrepareSkinning]");
}
}

namespace NRadEngine {
void CPhSkeleton::PoseImmediate(CAnimPose &pose) const {
    CPhBody *drive = 0;
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i) {
        drive = joints[i].driver.ResolveBody();
        if (drive)
            break;
    }
    if (pose.Space() != eJointPoseJointSpace)
        pose.ToSpace(eJointPoseJointSpace);
    CTransfQ driverxform(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (drive) {
        const unsigned int polarized = drive->PolarizationK() == 1.0f;
        driverxform.Append(CTransfQ(drive->ParticleImmediate(drive->pidx), polarized ? drive->Polarization() : drive->OrientImmediate(), 1.0f));
    }
    CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
    CThreadData<CStackAllocator, 0> salloc;
    CTransfQ *worldtojointxforms = (CTransfQ *)salloc->DirectAlloc(joints.Used() * sizeof(CTransfQ), 0);
    const CTable<SSkeletonJoint> &skeljoints = pose.Skeleton().JointTree();
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i) {
        const CPhJoint &j = joints[i];
        worldtojointxforms[i] = j.World().Inverse();
        if (j.PotentiallySkinned() || j.Driver().Id() != 0xffffffff) {
            CTransfQ &posejoint = posejoints[i];
            if (j.Driver().Id() != 0xffffffff)
                posejoint = CTransfQ::CalcLocal(driverxform, j.World());
            else
                posejoint = j.World();
            if (posejoint.R().w < 0.0f)
                posejoint.R().C4Vector::operator*=(-1.0f);
            if (skeljoints[i].parent != 0xffffffff) {
                if (j.Driver().Id() != 0xffffffff) {
                    const unsigned int parent = skeljoints[i].parent;
                    posejoints[parent] = posejoint;
                    posejoints[parent].R() = CQuaternion();
                    posejoints[parent].S() = 1.0f;
                    worldtojointxforms[parent] = CTransfQ::CalcChild(driverxform, posejoints[parent]).Inverse();
                    posejoint = j.World();
                }
                posejoint.Append(worldtojointxforms[skeljoints[i].parent]);
            }
        }
    }
    pose.SetSpace(eJointPoseJointSpace);
    salloc->DirectFree((const char *)worldtojointxforms, 0);
}
}

namespace NRadEngine {
void CPhSkeleton::SetPose(const CAnimPose &pose, const CTransfQ &toworld) {
    unsigned int modified = 0;
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i) {
        const unsigned int idx = data.updateorder[i];
        CPhJoint &c = joints[idx];
        if (c.PotentiallySkinned() || c.driver.Id() != 0xffffffff) {
            CTransfQ old = c.world;
            CTransfQ joint(C3Vector(0.0f), CQuaternion(), 1.0f);
            pose.Joint(idx, joint);
            c.world = joint;
            c.world.Append(toworld);
            c.desired = c.driver.Id() != 0xffffffff ? joint : CTransfQ::CalcLocal(c.ParentFrame(), c.world);
            c.local = c.desired;
            modified |= c.world.T() != old.T() || c.world.R() != old.R();
        }
    }
    if (modified && FullAnim()) {
        CPhZone &zone = ItemZone();
        const unsigned int lock = !zone.InSimulation();
        for (unsigned __int64 i = 0; i < data.clusters.Used(); ++i) {
            CPhBody *b = bodies[data.clusters[i].bodyidx].ResolveBody();
            if (b && b->Active()) {
                if (lock)
                    zone.MTLock();
                b->ResetHysteresis(0);
                if (lock)
                    zone.MTUnlock();
            }
        }
    }
}
}

namespace NRadEngine {
void CPhSkeleton::SetOrigin(const CTransfQ &trans) {
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i)
        joints[i].SetOrigin(trans);
}
}
