#pragma once

#include "engine/libs/animation/cskeletonresource.h"
#include "engine/libs/animation/canimbindings.h"
#include "engine/libs/animation/cjointcache.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/canimposestack.h"
#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/ctransitionmanager.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SSkeletonChannelLinkPoint; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { struct SAnimUpdatePoseContext; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CJointCache; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CAttachment; }
namespace NRadEngine { class CSkeletonResource; }
namespace NRadEngine {
struct SAnimUpdatePoseContext {
public:
    ::NRadEngine::SAnimComputePoseContext options;
    unsigned __int64 flags;
    void (* completecb)(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
    void *cbdata1;
    unsigned __int64 cbdata2;
    SAnimUpdatePoseContext();
};
}
static_assert(sizeof(::NRadEngine::SAnimUpdatePoseContext) == 64, "sizeof NRadEngine::SAnimUpdatePoseContext");
static_assert(offsetof(::NRadEngine::SAnimUpdatePoseContext, options) == 0, "offsetof NRadEngine::SAnimUpdatePoseContext::options");
static_assert(offsetof(::NRadEngine::SAnimUpdatePoseContext, flags) == 32, "offsetof NRadEngine::SAnimUpdatePoseContext::flags");
static_assert(offsetof(::NRadEngine::SAnimUpdatePoseContext, completecb) == 40, "offsetof NRadEngine::SAnimUpdatePoseContext::completecb");
static_assert(offsetof(::NRadEngine::SAnimUpdatePoseContext, cbdata1) == 48, "offsetof NRadEngine::SAnimUpdatePoseContext::cbdata1");
static_assert(offsetof(::NRadEngine::SAnimUpdatePoseContext, cbdata2) == 56, "offsetof NRadEngine::SAnimUpdatePoseContext::cbdata2");
namespace NRadEngine {
class CAnimController {
public:
    template <class T0> struct SChannelAnimator;
    template <> struct SChannelAnimator<float> {
    public:
        unsigned int channelidx;
        float blend;
        float value;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        unsigned int fadeout;
        unsigned int fadetimer;
        void SetFinished();
        void SetPersistent(unsigned int);
        unsigned int Additive() const;
        unsigned int Multiplicative() const;
        unsigned int Finished() const;
        unsigned int Persistent() const;
        unsigned int IsAlias() const;
    };
public:
    enum EAnimatorType : int { eReplace = 0, eAdditive = 1, eMultiplicative = 2 };
    ::NRadEngine::CSymbol64 skeletonname;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CSkeletonResource> skelresource;
    const ::NRadEngine::CSkeletonData * skeleton;
    ::NRadEngine::CAnimPoseStack posestack;
    ::NRadEngine::CAnimSampleMaskStack maskstack;
    ::NRadEngine::CAnimBindings bindings;
    ::NRadEngine::CTransitionManager transmgr;
    ::NRadEngine::CTransitionManager iktransmgr;
    ::NRadEngine::CTransfQ delta;
    float timescale;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CJointCache jointcache;
    unsigned __int64 ikdisabledcount;
    ::NRadEngine::CSpinLockPtr animatorlock;
    ::NRadEngine::CPool<::NRadEngine::CAnimController::SChannelAnimator<float>,0,0> realanimators;
protected:
    void ResetPose();
    void SetAnimDirty();
    unsigned int FindFinishedAnimator(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int FlattenFinishedAnimator(unsigned int);
    static float FindChannelLinkSourceValue(const ::NRadEngine::CSkeletonData &, const ::NRadEngine::SSkeletonChannelLinkPoint &, const ::NRadEngine::CAnimPose &);
    static void UpdateAnimatorsCallback(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
    static void UpdateJointCacheCallback(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
    void UpdateRealAnimators();
    void FlattenAllFinishedAnimators();
    void UpdateChannelLinks();
public:
    CAnimController();
    ~CAnimController();
    int Initialize(::NRadEngine::CSymbol64, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> *, unsigned int);
    int Shutdown();
    void ShutdownAnimationTriggers();
    int SetIKChain(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int SetIKChain(::NRadEngine::SPlayAnimSpec &);
    int PlayAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int PlayAnim(::NRadEngine::SPlayAnimSpec &);
    void KillAnimationRoot();
    void KillAnim(::NRadEngine::CTarget, ::NRadEngine::CSymbol64);
    void FlushDeadAnims();
    void UpdateTime(__int64);
    void UpdateDeltaTransform(unsigned int);
    void UpdatePose(::NRadEngine::SAnimUpdatePoseContext &);
    void FinalizeUpdateTime();
    unsigned int IsDirty() const;
    unsigned int IsJustInitialized() const;
    void ClearDelta() {
        delta.SetI();
        if (transmgr.Root())
            transmgr.Root()->ResetDeltaTransform();
    }
    const ::NRadEngine::CAnimPose & CurrentPose() const;
    ::NRadEngine::CAnimPose & CurrentPose();
    const ::NRadEngine::CTransfQ & Delta() const;
    const ::NRadEngine::CJointCache & JointCache() const;
    ::NRadEngine::CJointCache & JointCache();
    float TimeScale() const;
    ::NRadEngine::CAnimBindings & Bindings();
    const ::NRadEngine::CAnimBindings & Bindings() const;
    unsigned int JointIndex(::NRadEngine::CSymbol64) const;
    unsigned int CameraIndex(::NRadEngine::CSymbol64) const;
    unsigned int HasChannelID(::NRadEngine::CSymbol64) const;
    int GenerateRealAnimator(::NRadEngine::CSymbol64, ::NRadEngine::CAnimController::EAnimatorType, float, float, unsigned int, unsigned __int64 &);
    void UpdateRealAnimator(unsigned __int64 handle, float newvalue, float newblend) {
        RAD_ASSERT(handle != (unsigned __int64)-1);
        CSpinLocker _l(animatorlock, 0, 1);
        SChannelAnimator<float> &animator = realanimators.Get(uint32_(handle));
        RAD_ASSERT(!animator.Finished() && animator.fadeout == 0);
        animator.value = newvalue;
        animator.blend = newblend;
        SetAnimDirty();
    }
    void TerminateRealAnimator(unsigned __int64, unsigned int);
    unsigned int HasActiveAnimators() const;
    void SetMaxRealAnimators(unsigned __int64);
    ::NRadEngine::CEvaluator * GetRootEvaluator();
    const ::NRadEngine::CEvaluator * GetRootEvaluator() const;
    ::NRadEngine::CEvaluator * GetRootIKEvaluator();
    const ::NRadEngine::CEvaluator * GetRootIKEvaluator() const;
    ::NRadEngine::CAnimEvaluator * GetPrimaryEvaluator();
    ::NRadEngine::CEvaluator * GetEvaluatorByName(::NRadEngine::CSymbol64, ::NRadEngine::EEvalType);
    ::NRadEngine::CAnimTree * AnimTree(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    const ::NRadEngine::CPool<::NRadEngine::CAnimTree *,0,0> & AnimTrees() const;
    ::NRadEngine::CPool<::NRadEngine::CAnimController::SChannelAnimator<float>,0,0> & RealAnimators();
    const ::NRadEngine::CPool<::NRadEngine::CAnimController::SChannelAnimator<float>,0,0> & RealAnimators() const;
    void UpdateResumeCache(::NRadEngine::CAttachment &, ::NRadEngine::CSymbol64);
    void SetTimeScale(float);
    void SetAnimPoseDirty(unsigned int);
    void SetIKPoseDirty(unsigned int);
    void SetDisableIK(unsigned int);
    unsigned int IsFinished() const;
    unsigned int RequiresPoseUpdate() const;
    unsigned int RequiresIKUpdate() const;
    const ::NRadEngine::CSkeletonResource & Skeleton() const;
    const ::NRadEngine::CSymbol64 SkeletonName() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimController::SChannelAnimator<float>) == 24, "sizeof ::NRadEngine::CAnimController::SChannelAnimator<float>");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, channelidx) == 0, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::channelidx");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, blend) == 4, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::blend");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, value) == 8, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::value");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, flags) == 12, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::flags");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, fadeout) == 16, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::fadeout");
static_assert(offsetof(::NRadEngine::CAnimController::SChannelAnimator<float>, fadetimer) == 20, "offsetof ::NRadEngine::CAnimController::SChannelAnimator<float>::fadetimer");
static_assert(sizeof(::NRadEngine::CAnimController) == 1592, "sizeof NRadEngine::CAnimController");
static_assert(offsetof(::NRadEngine::CAnimController, skeletonname) == 0, "offsetof NRadEngine::CAnimController::skeletonname");
static_assert(offsetof(::NRadEngine::CAnimController, skelresource) == 8, "offsetof NRadEngine::CAnimController::skelresource");
static_assert(offsetof(::NRadEngine::CAnimController, skeleton) == 32, "offsetof NRadEngine::CAnimController::skeleton");
static_assert(offsetof(::NRadEngine::CAnimController, posestack) == 40, "offsetof NRadEngine::CAnimController::posestack");
static_assert(offsetof(::NRadEngine::CAnimController, maskstack) == 544, "offsetof NRadEngine::CAnimController::maskstack");
static_assert(offsetof(::NRadEngine::CAnimController, bindings) == 680, "offsetof NRadEngine::CAnimController::bindings");
static_assert(offsetof(::NRadEngine::CAnimController, transmgr) == 808, "offsetof NRadEngine::CAnimController::transmgr");
static_assert(offsetof(::NRadEngine::CAnimController, iktransmgr) == 1080, "offsetof NRadEngine::CAnimController::iktransmgr");
static_assert(offsetof(::NRadEngine::CAnimController, delta) == 1352, "offsetof NRadEngine::CAnimController::delta");
static_assert(offsetof(::NRadEngine::CAnimController, timescale) == 1384, "offsetof NRadEngine::CAnimController::timescale");
static_assert(offsetof(::NRadEngine::CAnimController, flags) == 1388, "offsetof NRadEngine::CAnimController::flags");
static_assert(offsetof(::NRadEngine::CAnimController, jointcache) == 1392, "offsetof NRadEngine::CAnimController::jointcache");
static_assert(offsetof(::NRadEngine::CAnimController, ikdisabledcount) == 1448, "offsetof NRadEngine::CAnimController::ikdisabledcount");
static_assert(offsetof(::NRadEngine::CAnimController, animatorlock) == 1456, "offsetof NRadEngine::CAnimController::animatorlock");
static_assert(offsetof(::NRadEngine::CAnimController, realanimators) == 1472, "offsetof NRadEngine::CAnimController::realanimators");

namespace NRadEngine {
inline const CAnimPose &CAnimController::CurrentPose() const { return posestack.BasePose(); }
inline CAnimPose &CAnimController::CurrentPose() { return posestack.BasePose(); }
inline unsigned int CAnimController::JointIndex(CSymbol64 name) const { return skeleton->JointLookup(name); }
inline unsigned int CAnimController::HasChannelID(CSymbol64 name) const {
    return skeleton->ChannelIDLookup(name) != 0xffffffff || skeleton->ChannelAliasLookup(name) != 0xffffffff;
}
inline unsigned int CAnimController::HasActiveAnimators() const { return !realanimators.Empty(); }
inline CEvaluator *CAnimController::GetRootEvaluator() { return transmgr.Root(); }
inline CEvaluator *CAnimController::GetRootIKEvaluator() { return iktransmgr.Root(); }
inline unsigned int CAnimController::RequiresPoseUpdate() const { return flags.True(0x1); }
inline unsigned int CAnimController::RequiresIKUpdate() const { return iktransmgr.Root() && flags.True(0x2) && ikdisabledcount == 0; }
}
inline const NRadEngine::CSkeletonResource &NRadEngine::CAnimController::Skeleton() const { return *skelresource.Resource(); }

#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
inline CAnimBindings &CAnimController::Bindings() { return bindings; }
inline const CTransfQ &CAnimController::Delta() const { return delta; }
inline void CAnimController::SetTimeScale(float scale) { timescale = scale; }
inline void CAnimController::SetMaxRealAnimators(unsigned __int64 maxanimators) {
    RAD_ASSERT(realanimators.Empty());
    realanimators.SetMaxUsed(uint32_(maxanimators));
}
}

namespace NRadEngine {
inline unsigned int CAnimController::SChannelAnimator<float>::Additive() const { return flags.True(1); }
inline unsigned int CAnimController::SChannelAnimator<float>::Multiplicative() const { return flags.True(2); }
inline unsigned int CAnimController::SChannelAnimator<float>::Finished() const { return flags.True(4); }
inline unsigned int CAnimController::SChannelAnimator<float>::Persistent() const { return flags.True(8); }
inline unsigned int CAnimController::SChannelAnimator<float>::IsAlias() const { return flags.True(0x10); }
inline void CAnimController::SChannelAnimator<float>::SetFinished() { flags.Set(4); }
inline void CAnimController::SChannelAnimator<float>::SetPersistent(unsigned int persistent) { flags.SetTo(8, persistent); }
inline void CAnimController::SetAnimDirty() {
    flags.Set(4);
    flags.Set(1);
}
}

inline NRadEngine::SAnimUpdatePoseContext::SAnimUpdatePoseContext() : flags(0), completecb(0), cbdata1(0), cbdata2(0) {}

#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
}

#include "threading/cspinlocker.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline void CAnimController::SetAnimPoseDirty(unsigned int dirty) { flags.SetTo(1, dirty); }
inline void CAnimController::SetIKPoseDirty(unsigned int dirty) { flags.SetTo(2, dirty); }
}

namespace NRadEngine {
inline const CJointCache &CAnimController::JointCache() const { return jointcache; }
}
