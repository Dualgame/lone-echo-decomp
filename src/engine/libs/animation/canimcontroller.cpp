#include "animation/ctransitionmanager.h"
#include "animation/canimtree.h"
#include "animation/cattachment.h"
#include "animation/cevaluator.h"
#include "animation/data/skeletontypes.h"
#include "animation/data/canimpose.h"
#include "animation/canimcontroller.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "engine/libs/threading/cthreaddata.h"

namespace NRadEngine {
CAnimController::CAnimController()
    : skeletonname(kEmptySymbol), skeleton(0), delta(C3Vector(0.0f), CQuaternion(), 1.0f), timescale(1.0f), flags(0), ikdisabledcount(0), animatorlock(CMemoryContext::Current()), realanimators(0x20, 0)
{
}
}

namespace NRadEngine {
CAnimController::~CAnimController()
{
    OutputError(Shutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
int CAnimController::Initialize(CSymbol64 skelname, const CTable<CSymbol64> *cachedjoints, unsigned int transflags) {
    skeletonname = skelname;
    if (int erval = skelresource.LoadAndInit(skeletonname, 0))
        return erval;
    skeleton = &skelresource.Resource()->SkelData();
    posestack.Initialize(*skeleton);
    posestack.BasePose().Copy(skelresource.Resource()->BindPose());
    posestack.BasePose().ToSpace(eJointPoseObjectSpace);
    if (cachedjoints)
        jointcache.Initialize(*cachedjoints, *skeleton);
    transmgr.Initialize(transflags);
    iktransmgr.Initialize(0);
    flags.Set(8);
    return 0;
}
}

namespace NRadEngine {
int CAnimController::Shutdown()
{
    transmgr.Shutdown();
    iktransmgr.Shutdown();
    posestack.Shutdown();
    RAD_RETURN_ON_ERROR(skelresource.UnloadAndShutdown());
    skeletonname = kEmptySymbol;
    return 0;
}
}

namespace NRadEngine {
int CAnimController::SetIKChain(SPlayAnimSpec &spec) { return iktransmgr.PlayAnimation(spec, *skeleton, bindings); }
}

namespace NRadEngine {
int CAnimController::PlayAnim(SPlayAnimSpec &spec)
{
    RAD_RETURN_ON_ERROR(transmgr.PlayAnimation(spec, *skeleton, bindings));
    SetAnimDirty();
    if (spec.flags.True(2))
        UpdateDeltaTransform(0);
    return 0;
}
}
namespace NRadEngine {
void CAnimController::KillAnimationRoot()
{
    flags.Set(5u);
    transmgr.KillRoot();
}
}

namespace NRadEngine {
void CAnimController::FlushDeadAnims()
{
    transmgr.CleanUp();
}
}

namespace NRadEngine {
void CAnimController::UpdateTime(__int64 elapsed) {
    const __int64 scaledtime = static_cast<__int64>(CMath::Round(timescale * static_cast<float>(elapsed)));
    bindings.AdvanceTime(scaledtime);
    const unsigned int treedirty = transmgr.AdvanceUTime(scaledtime);
    if (treedirty || flags.True(4)) {
        flags.Set(1);
        flags.Clear(4);
    }
}
}

namespace NRadEngine {
void CAnimController::UpdateDeltaTransform(unsigned int composite)
{
    CEvaluator *root = transmgr.Root();
    if (root && skeleton->ZeroJoint() != -1) {
        if (!composite)
            root->SetFlag(0x80, 1);
        root->UpdateDeltaTransform(skeleton->ZeroJoint());
        if (!composite)
            root->SetFlag(0x80, 0);
        delta = root->deltatransform;
    } else {
        delta.SetI();
    }
}
}

namespace NRadEngine {
inline void CAnimController::ResetPose() { posestack.BasePose().Copy(skelresource.Resource()->BindPose()); }
}

namespace NRadEngine {
unsigned int CAnimController::FindFinishedAnimator(unsigned int chnlidx, unsigned int additive, unsigned int multiplicative, unsigned int isalias, unsigned int finishidx)
{
    for (unsigned int i = realanimators.Iterate(0xffffffff); i != 0xffffffff; i = realanimators.Iterate(i)) {
        if (i == finishidx)
            break;
        SChannelAnimator<float> &anim = realanimators.Get(i);
        const unsigned int match = anim.Finished() && anim.Persistent() && anim.Additive() == additive && anim.Multiplicative() == multiplicative && anim.IsAlias() == isalias && anim.fadetimer == 0 && anim.channelidx == chnlidx;
        if (match)
            return i;
    }
    return 0xffffffff;
}
}

namespace NRadEngine {
unsigned int CAnimController::FlattenFinishedAnimator(unsigned int animatoridx)
{
    SChannelAnimator<float> &rhs = realanimators.Get(animatoridx);
    RAD_ASSERT(rhs.Finished());
    RAD_ASSERT(rhs.Persistent());
    unsigned int flattened = 0;
    const unsigned int flattento = FindFinishedAnimator(rhs.channelidx, rhs.Additive(), rhs.Multiplicative(), rhs.IsAlias(), animatoridx);
    if (flattento != 0xffffffff) {
        SChannelAnimator<float> &lhs = realanimators.Get(flattento);
        if (rhs.Additive()) {
            RAD_ASSERT(lhs.blend == 1.0f);
            lhs.value += rhs.value * rhs.blend;
        } else if (rhs.Multiplicative()) {
            RAD_ASSERT(lhs.blend == 1.0f);
            lhs.value *= rhs.value * rhs.blend;
        } else {
            const float flhs = lhs.blend * lhs.value;
            lhs.blend = lhs.blend + rhs.blend - lhs.blend * rhs.blend;
            lhs.value = flhs + rhs.blend * rhs.value - flhs * rhs.blend;
            lhs.value /= lhs.blend;
        }
        flattened = 1;
    } else if (rhs.Additive() || rhs.Multiplicative()) {
        rhs.value *= rhs.blend;
        rhs.blend = 1.0f;
    }
    return flattened;
}
}

namespace NRadEngine {
void CAnimController::UpdateRealAnimators()
{
    RAD_ASSERT(!realanimators.Empty());
    CSpinLocker _l(animatorlock, 0, 1);
    CAnimPose &pose = CurrentPose();
    CTable<float> &reals = pose.Reals();
    unsigned int current = realanimators.Iterate(0xffffffff);
    while (current != 0xffffffff) {
        SChannelAnimator<float> &animator = realanimators.Get(current);
        float blend = animator.blend;
        if (animator.fadeout > 0) {
            const unsigned int timedelta = uint32_(CGlobal<CClock>::Instance()->TimeDeltaUs());
            if (animator.fadetimer <= timedelta) {
                animator.fadetimer = 0;
                animator.SetFinished();
            } else {
                animator.fadetimer -= timedelta;
            }
            blend *= (float)animator.fadetimer / (float)animator.fadeout;
            SetAnimDirty();
        }
        if (animator.IsAlias()) {
            const SChannelAliasGroup &group = skeleton->ChannelAliasGroups()[animator.channelidx];
            const CTable<unsigned int> &indices = skeleton->ChannelAliasIndices();
            if (animator.Additive()) {
                for (unsigned __int64 i = group.start, end = group.start + group.count; i < end; ++i) {
                    const unsigned __int64 chnlidx = indices[i];
                    reals[chnlidx] += blend * animator.value;
                }
            } else if (animator.Multiplicative()) {
                for (unsigned __int64 i = group.start, end = group.start + group.count; i < end; ++i) {
                    const unsigned __int64 chnlidx = indices[i];
                    reals[chnlidx] *= blend * animator.value;
                }
            } else {
                for (unsigned __int64 i = group.start, end = group.start + group.count; i < end; ++i) {
                    float &real = reals[indices[i]];
                    real = CMath::Lerp(blend, real, animator.value);
                }
            }
        } else {
            float &real = reals[animator.channelidx];
            if (animator.Additive())
                real += blend * animator.value;
            else if (animator.Multiplicative())
                real *= blend * animator.value;
            else
                real = CMath::Lerp(blend, real, animator.value);
        }
        unsigned int remove = 0;
        if (animator.Finished()) {
            if (animator.Persistent() && CMath::FuzzyCmpGT(animator.blend, 0.0f, 4.76837158e-07f))
                remove = FlattenFinishedAnimator(current);
            else
                remove = 1;
        }
        current = remove ? realanimators.Remove(current) : realanimators.Iterate(current);
    }
    SetAnimDirty();
}
}

namespace NRadEngine {
void CAnimController::FlattenAllFinishedAnimators()
{
    RAD_ASSERT(!realanimators.Empty());
    unsigned int current = realanimators.Iterate(0xffffffff);
    while (current != 0xffffffff) {
        SChannelAnimator<float> &animator = realanimators.Get(current);
        unsigned int remove = 0;
        if (animator.Finished()) {
            if (animator.Persistent() && CMath::FuzzyCmpGT(animator.blend, 0.0f, 4.76837158e-07f))
                remove = FlattenFinishedAnimator(current);
            else
                remove = 1;
        }
        current = remove ? realanimators.Remove(current) : realanimators.Iterate(current);
    }
    SetAnimDirty();
}
}

namespace NRadEngine {
float CAnimController::FindChannelLinkSourceValue(const CSkeletonData &skel, const SSkeletonChannelLinkPoint &linkdata, const CAnimPose &pose)
{
    switch (linkdata.type) {
    case 0:
        return pose.data.reals[linkdata.index];
    case 2:
        return pose.data.reals[skel.ChannelAliasIndices()[skel.ChannelAliasGroups()[linkdata.index].start]];
    case 1: {
        const CTransfQ &transf = pose.TransformUsage(eJointTransform)[linkdata.index];
        switch (linkdata.jointcmp) {
        case 0:
        case 1:
        case 2:
            return transf.T()[linkdata.jointcmp];
        case 3:
        case 4:
        case 5: {
            float angles[3];
            transf.R().ToEulerAngles(angles[1], angles[0], angles[2]);
            return angles[linkdata.jointcmp - 3] * 57.2957802f;
        }
        case 6:
            return transf.S();
        }
        break;
    }
    }
    return 0.0f;
}
}

namespace NRadEngine {
static void SetChannelLinkTargetValue(const CSkeletonData &skeleton, const SSkeletonChannelLinkPoint &linkdata, CAnimPose &pose, float val, unsigned int additive)
{
    switch (linkdata.type) {
    case 0:
        if (additive)
            pose.Reals()[linkdata.index] += val;
        else
            pose.Reals()[linkdata.index] = val;
        break;
    case 2: {
        const SChannelAliasGroup &group = skeleton.ChannelAliasGroups()[linkdata.index];
        const CTable<unsigned int> &indices = skeleton.ChannelAliasIndices();
        float *reals = pose.Reals().Get();
        if (additive) {
            for (unsigned __int64 i = group.start, end = group.start + group.count; i < end; ++i)
                reals[indices[i]] += val;
        } else {
            for (unsigned __int64 i = group.start, end = group.start + group.count; i < end; ++i)
                reals[indices[i]] = val;
        }
        break;
    }
    case 1: {
        CTransfQ &joint = pose.TransformUsage(eJointTransform)[linkdata.index];
        switch (linkdata.jointcmp) {
        case 0:
        case 1:
        case 2:
            if (additive)
                joint.T()[linkdata.jointcmp] += val;
            else
                joint.T()[linkdata.jointcmp] = val;
            break;
        case 3:
        case 4:
        case 5: {
            float rot[3];
            joint.R().ToEulerAngles(rot[1], rot[0], rot[2]);
            if (additive)
                rot[linkdata.jointcmp - 3] += val * 0.0174532924f;
            else
                rot[linkdata.jointcmp - 3] = val * 0.0174532924f;
            joint.R().FromEulerAngles(rot[1], rot[0], rot[2]);
            break;
        }
        case 6:
            if (additive)
                joint.S() += val;
            else
                joint.S() = val;
            break;
        }
        break;
    }
    default:
        RAD_ASSERT(false);
        break;
    }
}
}

namespace NRadEngine {
void CAnimController::UpdateChannelLinks()
{
    RAD_ASSERT(skeleton->ChannelLinks().Used() > 0);
    CAnimPose &pose = CurrentPose();
    for (unsigned __int64 i = 0, count = skeleton->ChannelLinks().Used(); i < count; ++i) {
        const SSkeletonChannelLink &link = skeleton->ChannelLinks()[i];
        float val = FindChannelLinkSourceValue(*skeleton, link.source, pose);
        if (link.quantizer != 0xffffffff)
            val = skeleton->Quantizers()[link.quantizer][val];
        SetChannelLinkTargetValue(*skeleton, link.target, pose, val, link.additive);
    }
}

void CAnimController::UpdateAnimatorsCallback(const CAnimPose &, SPerAnimTypeTRS<CAnimPoseFlags> &, void *data1, unsigned __int64)
{
    CAnimController *controller = (CAnimController *)data1;
    if (!controller->realanimators.Empty())
        controller->UpdateRealAnimators();
    if (controller->skeleton->ChannelLinks().Used() > 0)
        controller->UpdateChannelLinks();
}
}

namespace NRadEngine {
void CAnimController::UpdateJointCacheCallback(const CAnimPose &pose, SPerAnimTypeTRS<CAnimPoseFlags> &valids, void *data1, unsigned __int64 data2) {
    CAnimController *self = static_cast<CAnimController *>(data1);
    const CAnimSampleMask *mask = reinterpret_cast<const CAnimSampleMask *>(data2);
    self->jointcache.Update(pose, mask);
}
}

namespace NRadEngine {
void CAnimController::UpdatePose(SAnimUpdatePoseContext &context)
{
    CStackAllocator *stackalloc = CThreadData<CStackAllocator, 0>::Instance();
    CAnimCommandBuffer *cmdbufferptr = 0;
    {
        CAllocatorSelect as_(stackalloc);
        cmdbufferptr = RAD_NEW_IN_(*stackalloc, CAnimCommandBuffer);
    }
    CAnimCommandBuffer &cmdbuffer = *cmdbufferptr;
    RAD_ASSERT(cmdbuffer.IsEmpty());
    RAD_ASSERT(context.options.mask == 0 || context.options.mask->Enabled());
    flags.Clear(8);
    unsigned int needspaceconversion = 0;
    const unsigned int isearlyupdate = context.flags & 4;
    if ((context.flags & 1) && flags.True(1)) {
        if (!isearlyupdate)
            ResetPose();
        CEvaluator *root = transmgr.Root();
        if (root) {
            if (!isearlyupdate) {
                SAnimUpdateContext uctxt;
                root->AdvanceUTime(0, uctxt);
            }
            CAnimEvalContext evalctxt(*skeleton, cmdbuffer, maskstack);
            CAnimSampleMaskContext mc(maskstack, context.options.mask);
            root->Evaluate(evalctxt);
            root->SetUpdated();
        }
        needspaceconversion = 1;
        if (!isearlyupdate)
            flags.Clear(1);
        flags.Set(2);
    }
    const unsigned int updateanimators = !isearlyupdate && (!realanimators.Empty() || skeleton->ChannelLinks().Used() > 0);
    if (updateanimators) {
        SAnimCallbackCmd &cmd = cmdbuffer.Callback();
        cmd.callback = &UpdateAnimatorsCallback;
        cmd.data1 = this;
        cmd.data2 = 0;
    }
    if (needspaceconversion)
        cmdbuffer.JointSpace().space = eJointPoseObjectSpace;
    if ((context.flags & 2) && RequiresIKUpdate()) {
        CEvaluator *root = iktransmgr.Root();
        RAD_ASSERT(root);
        CAnimEvalContext evalctxt(*skeleton, cmdbuffer, maskstack);
        root->Evaluate(evalctxt);
        root->SetUpdated();
        flags.Clear(2);
    }
    if (jointcache.Active()) {
        SAnimCallbackCmd &cmd = cmdbuffer.Callback();
        cmd.callback = &UpdateJointCacheCallback;
        cmd.data1 = this;
        cmd.data2 = (unsigned __int64)context.options.mask;
    }
    if (context.completecb) {
        SAnimCallbackCmd &cmd = cmdbuffer.Callback();
        cmd.callback = context.completecb;
        cmd.data1 = context.cbdata1;
        cmd.data2 = context.cbdata2;
    }
    cmdbuffer.Run(posestack, context.options);
    {
        CAllocatorSelect as_(stackalloc);
        RAD_DELETE_IN_(*stackalloc, cmdbufferptr);
        cmdbufferptr = 0;
    }
}
}

namespace NRadEngine {
void CAnimController::FinalizeUpdateTime()
{
    transmgr.FinalizeAdvanceUTime();
}
}

namespace NRadEngine {
int CAnimController::GenerateRealAnimator(CSymbol64 channelid, EAnimatorType type, float initialvalue, float initialblend, unsigned int persistent, unsigned __int64 &outanimator)
{
    CSpinLocker _l(animatorlock, 0, 1);
    outanimator = (unsigned __int64)-1;
    unsigned int channelidx = skeleton->ChannelIDLookup(channelid);
    unsigned int isalias = 0;
    if (channelidx == 0xffffffff) {
        channelidx = skeleton->ChannelAliasLookup(channelid);
        if (channelidx != 0xffffffff)
            isalias = 1;
    }
    if (channelidx == 0xffffffff)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimcontroller.cpp", 844, RAD_SYM("RAD:DATA ERROR"), "Invalid channel ID or channel alias ID '%s' specified while animating rig '%s'", channelid.String(), skeletonname.String());
    SChannelAnimator<float> animator;
    animator.channelidx = channelidx;
    animator.value = initialvalue;
    animator.blend = initialblend;
    animator.flags = 0;
    animator.fadeout = 0;
    animator.fadetimer = 0;
    animator.SetPersistent(persistent);
    if (isalias)
        animator.flags.Set(0x10);
    if (type == eAdditive)
        animator.flags.Set(1);
    else if (type == eMultiplicative)
        animator.flags.Set(2);
    else
        RAD_ASSERT(type == eReplace);
    if (realanimators.Full())
        FlattenAllFinishedAnimators();
    if (realanimators.Full()) {
        outanimator = (unsigned __int64)-1;
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimcontroller.cpp", 880, RAD_SYM("RAD:DATA ERROR"), "Failed to create animator for channel ID or alias '%s' on rig  '%s'. Increase the max real animators.", channelid.String(), skeletonname.String());
    }
    outanimator = uint64_(realanimators.Add(animator));
    SetAnimDirty();
    return 0;
}
}

namespace NRadEngine {
void CAnimController::TerminateRealAnimator(unsigned __int64 handle, unsigned int fadeout)
{
    RAD_ASSERT(handle != (unsigned __int64)-1);
    CSpinLocker _l(animatorlock, 0, 1);
    SChannelAnimator<float> &anim = realanimators.Get(uint32_(handle));
    RAD_ASSERT(!anim.Finished() && anim.fadeout == 0);
    RAD_ASSERT(!anim.Persistent() || fadeout == 0);
    if (fadeout > 0) {
        anim.fadeout = fadeout;
        anim.fadetimer = fadeout;
    } else {
        anim.SetFinished();
    }
    SetAnimDirty();
}
}

namespace NRadEngine {
CAnimTree *CAnimController::AnimTree(CSymbol64 name, CSymbol64 parentnode)
{
    return transmgr.AnimTree(name, parentnode);
}
}

namespace NRadEngine {
const CPool<CAnimTree *, 0, 0> &CAnimController::AnimTrees() const
{
    return transmgr.trees;
}
}

namespace NRadEngine {
CPool<CAnimController::SChannelAnimator<float>, 0, 0> &CAnimController::RealAnimators()
{
    return realanimators;
}
}

namespace NRadEngine {
void CAnimController::UpdateResumeCache(CAttachment &attachment, CSymbol64 name) {
    if (attachment.HasResumeCache()) {
        transmgr.UpdateResumeCache(attachment, name);
        attachment.SetHasResumeCache(0);
    }
}
}
