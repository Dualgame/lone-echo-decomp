#pragma once
#include "engine/libs/animation/cscaleevaluator.h"

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CRange; }
namespace NRadEngine {
class CSpeedEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    float blendamount;
    unsigned int pad;
    ::NRadEngine::CRange speedrange;
    ::NRadEngine::CBlender * blend;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CSpeedEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CSpeedEvaluator();
    void Initialize(::NRadEngine::CBlender *, float, float, ::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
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
    virtual void ResetDeltaTransform() { child->ResetDeltaTransform(); }
    virtual void AdjustDeltaTransform(const CTransfQ &trans)
    {
        deltatransform.Prepend(trans);
        child->AdjustDeltaTransform(trans);
    }
    virtual unsigned int Looping() const { return child->Looping(); }
    virtual void SetFlag(unsigned int f, unsigned int on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
    float BlendAmount() const;
    ::NRadEngine::CRange SpeedRange() const;
};
}
static_assert(sizeof(::NRadEngine::CSpeedEvaluator) == 120, "sizeof NRadEngine::CSpeedEvaluator");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, name) == 80, "offsetof NRadEngine::CSpeedEvaluator::name");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, blendamount) == 88, "offsetof NRadEngine::CSpeedEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, pad) == 92, "offsetof NRadEngine::CSpeedEvaluator::pad");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, speedrange) == 96, "offsetof NRadEngine::CSpeedEvaluator::speedrange");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, blend) == 104, "offsetof NRadEngine::CSpeedEvaluator::blend");
static_assert(offsetof(::NRadEngine::CSpeedEvaluator, child) == 112, "offsetof NRadEngine::CSpeedEvaluator::child");

namespace NRadEngine {
}

#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CSpeedEvaluator::~CSpeedEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
inline EEvalType CSpeedEvaluator::EvaluatorType() const { return (EEvalType)3; }
inline CAnimEvaluator* CSpeedEvaluator::GetPrimary() { return child->GetPrimary(); }
inline void CSpeedEvaluator::SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
inline void CSpeedEvaluator::SetLooping(unsigned a) { child->SetLooping(a); }
}
