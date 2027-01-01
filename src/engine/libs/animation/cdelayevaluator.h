#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CDelayEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 delay;
    unsigned __int64 startdelay;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CDelayEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CDelayEvaluator();
    void Initialize(unsigned __int64, ::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64);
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
    virtual void SetCurrentUTime(__int64 ut)
    {
        if (delay == 0 || (ut > 0 && (unsigned __int64)ut > delay))
        {
            child->SetCurrentUTime(ut - delay);
            delay = 0;
        }
        else
        {
            delay = CMath::Min(delay - ut, startdelay);
        }
    }
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned int Looping() const;
    virtual void SetFlag(unsigned int, unsigned int);
    unsigned __int64 UDelay() const;
    unsigned __int64 StartUDelay() const;
};
}
static_assert(sizeof(::NRadEngine::CDelayEvaluator) == 112, "sizeof NRadEngine::CDelayEvaluator");
static_assert(offsetof(::NRadEngine::CDelayEvaluator, name) == 80, "offsetof NRadEngine::CDelayEvaluator::name");
static_assert(offsetof(::NRadEngine::CDelayEvaluator, delay) == 88, "offsetof NRadEngine::CDelayEvaluator::delay");
static_assert(offsetof(::NRadEngine::CDelayEvaluator, startdelay) == 96, "offsetof NRadEngine::CDelayEvaluator::startdelay");
static_assert(offsetof(::NRadEngine::CDelayEvaluator, child) == 104, "offsetof NRadEngine::CDelayEvaluator::child");

namespace NRadEngine {
}

namespace NRadEngine {
inline CDelayEvaluator::~CDelayEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
inline EEvalType CDelayEvaluator::EvaluatorType() const { return (EEvalType)5; }
inline CAnimEvaluator* CDelayEvaluator::GetPrimary() { return child->GetPrimary(); }
inline float CDelayEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
inline void CDelayEvaluator::SetLooping(unsigned a) { child->SetLooping(a); }
inline void CDelayEvaluator::ResetDeltaTransform() { child->ResetDeltaTransform(); }
inline void CDelayEvaluator::AdjustDeltaTransform(const CTransfQ &trans) {
    deltatransform.Prepend(trans);
    CEvaluator *c = child;
    c->AdjustDeltaTransform(trans);
}
inline unsigned CDelayEvaluator::Looping() const { return child->Looping(); }
inline void CDelayEvaluator::SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
}
