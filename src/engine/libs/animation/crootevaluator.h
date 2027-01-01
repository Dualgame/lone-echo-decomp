#pragma once

#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/cattachment.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/animation/cphaseblendutil.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CAttachment; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CRootEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { struct STransitionParms; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum ETransitionMode : int; }
namespace NRadEngine { enum EAttachmentMode : int; }
namespace NRadEngine {
class CRootEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 treename;
    ::NRadEngine::CSymbol64 treeanimset;
    ::NRadEngine::EAttachmentMode mode;
    float blendamount;
    unsigned __int64 utime;
    unsigned __int64 udurationin;
    unsigned __int64 udurationout;
    unsigned __int64 transoffset;
    float smoothin;
    float smoothout;
    ::NRadEngine::ETransitionMode transmode;
    float blendcurvep;
    float blendcurves;
    float numtransphasesinv;
    float numphasesinv;
    unsigned int usephaseblendutil;
    ::NRadEngine::CPhaseBlendUtil phaseblendutil;
    ::NRadEngine::CAttachment * anchor;
    ::NRadEngine::CAttachment attachment;
    ::NRadEngine::CAttachment transattach;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CAnimSampleMask samplemask;
    ::NRadEngine::CAnimSampleMask refsamplemask;
    ::NRadEngine::CTransfQ posttransform;
    unsigned __int64 posttransjoint;
protected:
    static void PruneExcessTransitions(::NRadEngine::CRootEvaluator *, unsigned __int64);
    void KillTransition();
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CRootEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CRootEvaluator();
    void Initialize(::NRadEngine::CEvaluator *, const ::NRadEngine::CSkeletonData &, char *, char *);
    void AttachTo(::NRadEngine::CAttachment *);
    void TransitionFrom(::NRadEngine::CTarget, const ::NRadEngine::STransitionParms &, ::NRadEngine::CAnimSampleMask *, ::NRadEngine::CTarget);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual unsigned int SetOverrideEndTime(__int64);
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    ::NRadEngine::CEvaluator * Child() const;
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned int Looping() const;
    virtual ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CEvaluator * Attachment() const;
    ::NRadEngine::CEvaluator * TransitionAttachment() const;
    ::NRadEngine::ETransitionMode TransitionMode() const;
    ::NRadEngine::EAttachmentMode AttachmentMode() const;
    float BlendAmount() const;
    float BlendCurveP() const;
    float BlendCurveS() const;
    ::NRadEngine::CSymbol64 TreeName() const;
    ::NRadEngine::CSymbol64 TreeAnimSet() const;
    unsigned int NoSelfUpdate() const;
    unsigned int ChildPhase() const;
    unsigned int UseRealTrans() const;
    unsigned __int64 UDurationIn() const;
    unsigned __int64 UDurationOut() const;
    virtual void SetFlag(unsigned int, unsigned int);
    void SetTreeName(::NRadEngine::CSymbol64);
    void SetTreeAnimSet(::NRadEngine::CSymbol64);
    void SetNoSelfUpdate(unsigned int);
    void SetChildPhase(unsigned int);
    void SetUseRealTrans(unsigned int);
    void SetPostTrans(const ::NRadEngine::CTransfQ &, unsigned __int64);
    virtual __int64 CurrentUTime() const;
};
}
static_assert(sizeof(::NRadEngine::CRootEvaluator) == 736, "sizeof NRadEngine::CRootEvaluator");
static_assert(offsetof(::NRadEngine::CRootEvaluator, treename) == 80, "offsetof NRadEngine::CRootEvaluator::treename");
static_assert(offsetof(::NRadEngine::CRootEvaluator, treeanimset) == 88, "offsetof NRadEngine::CRootEvaluator::treeanimset");
static_assert(offsetof(::NRadEngine::CRootEvaluator, mode) == 96, "offsetof NRadEngine::CRootEvaluator::mode");
static_assert(offsetof(::NRadEngine::CRootEvaluator, blendamount) == 100, "offsetof NRadEngine::CRootEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CRootEvaluator, utime) == 104, "offsetof NRadEngine::CRootEvaluator::utime");
static_assert(offsetof(::NRadEngine::CRootEvaluator, udurationin) == 112, "offsetof NRadEngine::CRootEvaluator::udurationin");
static_assert(offsetof(::NRadEngine::CRootEvaluator, udurationout) == 120, "offsetof NRadEngine::CRootEvaluator::udurationout");
static_assert(offsetof(::NRadEngine::CRootEvaluator, transoffset) == 128, "offsetof NRadEngine::CRootEvaluator::transoffset");
static_assert(offsetof(::NRadEngine::CRootEvaluator, smoothin) == 136, "offsetof NRadEngine::CRootEvaluator::smoothin");
static_assert(offsetof(::NRadEngine::CRootEvaluator, smoothout) == 140, "offsetof NRadEngine::CRootEvaluator::smoothout");
static_assert(offsetof(::NRadEngine::CRootEvaluator, transmode) == 144, "offsetof NRadEngine::CRootEvaluator::transmode");
static_assert(offsetof(::NRadEngine::CRootEvaluator, blendcurvep) == 148, "offsetof NRadEngine::CRootEvaluator::blendcurvep");
static_assert(offsetof(::NRadEngine::CRootEvaluator, blendcurves) == 152, "offsetof NRadEngine::CRootEvaluator::blendcurves");
static_assert(offsetof(::NRadEngine::CRootEvaluator, numtransphasesinv) == 156, "offsetof NRadEngine::CRootEvaluator::numtransphasesinv");
static_assert(offsetof(::NRadEngine::CRootEvaluator, numphasesinv) == 160, "offsetof NRadEngine::CRootEvaluator::numphasesinv");
static_assert(offsetof(::NRadEngine::CRootEvaluator, usephaseblendutil) == 164, "offsetof NRadEngine::CRootEvaluator::usephaseblendutil");
static_assert(offsetof(::NRadEngine::CRootEvaluator, phaseblendutil) == 168, "offsetof NRadEngine::CRootEvaluator::phaseblendutil");
static_assert(offsetof(::NRadEngine::CRootEvaluator, anchor) == 248, "offsetof NRadEngine::CRootEvaluator::anchor");
static_assert(offsetof(::NRadEngine::CRootEvaluator, attachment) == 256, "offsetof NRadEngine::CRootEvaluator::attachment");
static_assert(offsetof(::NRadEngine::CRootEvaluator, transattach) == 296, "offsetof NRadEngine::CRootEvaluator::transattach");
static_assert(offsetof(::NRadEngine::CRootEvaluator, child) == 336, "offsetof NRadEngine::CRootEvaluator::child");
static_assert(offsetof(::NRadEngine::CRootEvaluator, samplemask) == 344, "offsetof NRadEngine::CRootEvaluator::samplemask");
static_assert(offsetof(::NRadEngine::CRootEvaluator, refsamplemask) == 520, "offsetof NRadEngine::CRootEvaluator::refsamplemask");
static_assert(offsetof(::NRadEngine::CRootEvaluator, posttransform) == 696, "offsetof NRadEngine::CRootEvaluator::posttransform");
static_assert(offsetof(::NRadEngine::CRootEvaluator, posttransjoint) == 728, "offsetof NRadEngine::CRootEvaluator::posttransjoint");
namespace NRadEngine {
inline CSymbol64 CRootEvaluator::TreeName() const { return treename; }
inline CSymbol64 CRootEvaluator::TreeAnimSet() const { return treeanimset; }
inline ETransitionMode CRootEvaluator::TransitionMode() const { return transmode; }
}

namespace NRadEngine {
inline unsigned int CRootEvaluator::NoSelfUpdate() const { return flags.True(0x100); }
inline unsigned int CRootEvaluator::ChildPhase() const { return flags.True(0x200); }
inline unsigned int CRootEvaluator::UseRealTrans() const { return flags.True(0x1000); }
inline unsigned __int64 CRootEvaluator::UDurationOut() const { return udurationout; }
inline void CRootEvaluator::SetUseRealTrans(unsigned int use) { flags.SetTo(0x1000, use); }
}

namespace NRadEngine {
inline float CRootEvaluator::BlendCurveP() const { return blendcurvep; }
inline float CRootEvaluator::BlendCurveS() const { return blendcurves; }
inline unsigned __int64 CRootEvaluator::UDurationIn() const { return udurationin; }
}

inline void NRadEngine::CRootEvaluator::SetTreeAnimSet(CSymbol64 a) { treeanimset = a; }

namespace NRadEngine {
inline void CRootEvaluator::SetChildPhase(unsigned int childphase) { flags.SetTo(0x200, childphase); }
}

inline void NRadEngine::CRootEvaluator::SetTreeName(NRadEngine::CSymbol64 a0) { treename = a0; }

namespace NRadEngine {
inline CSymbol64 CRootEvaluator::Name() const { return treename; }
}

namespace NRadEngine {
inline EEvalType CRootEvaluator::EvaluatorType() const { return (EEvalType)24; }
}
