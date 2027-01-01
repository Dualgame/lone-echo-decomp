#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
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
class CBlenderClockEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    float blendamount;
    unsigned int pad;
    ::NRadEngine::CBlender * blend;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CBlenderClockEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CBlenderClockEvaluator();
    void Initialize(::NRadEngine::CBlender *, ::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64);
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
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned int Looping() const;
    virtual void SetFlag(unsigned int, unsigned int);
    float BlendAmount() const;
    ::NRadEngine::CRange SpeedRange() const;
};
}
static_assert(sizeof(::NRadEngine::CBlenderClockEvaluator) == 112, "sizeof NRadEngine::CBlenderClockEvaluator");
static_assert(offsetof(::NRadEngine::CBlenderClockEvaluator, name) == 80, "offsetof NRadEngine::CBlenderClockEvaluator::name");
static_assert(offsetof(::NRadEngine::CBlenderClockEvaluator, blendamount) == 88, "offsetof NRadEngine::CBlenderClockEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CBlenderClockEvaluator, pad) == 92, "offsetof NRadEngine::CBlenderClockEvaluator::pad");
static_assert(offsetof(::NRadEngine::CBlenderClockEvaluator, blend) == 96, "offsetof NRadEngine::CBlenderClockEvaluator::blend");
static_assert(offsetof(::NRadEngine::CBlenderClockEvaluator, child) == 104, "offsetof NRadEngine::CBlenderClockEvaluator::child");

namespace NRadEngine {
inline EEvalType CBlenderClockEvaluator::EvaluatorType() const { return static_cast<EEvalType>(6); }
}

namespace NRadEngine {
inline CBlenderClockEvaluator::~CBlenderClockEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
inline CAnimEvaluator* CBlenderClockEvaluator::GetPrimary() { return child->GetPrimary(); }
inline void CBlenderClockEvaluator::SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
inline void CBlenderClockEvaluator::SetLooping(unsigned a) { child->SetLooping(a); }
inline void CBlenderClockEvaluator::ResetDeltaTransform() { child->ResetDeltaTransform(); }
inline void CBlenderClockEvaluator::AdjustDeltaTransform(const CTransfQ &trans) {
    deltatransform.Prepend(trans);
    CEvaluator *c = child;
    c->AdjustDeltaTransform(trans);
}
inline unsigned CBlenderClockEvaluator::Looping() const { return child->Looping(); }
inline void CBlenderClockEvaluator::SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
}
