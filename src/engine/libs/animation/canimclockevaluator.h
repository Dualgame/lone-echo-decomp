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
class CAnimClockEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    __int64 curutime;
    __int64 uduration;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CAnimClockEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CAnimClockEvaluator();
    void Initialize(::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float newprogress, SAnimUpdateContext &context)
    {
        unsigned int result = 0;
        if (!uduration) {
            UpdateBlendedUDuration(result);
            if (!uduration)
                uduration = effectiveuduration;
            if (!uduration)
                return 0;
        }
        curutime = (__int64)((float)uduration * newprogress);
        float progress = (float)curutime / (float)uduration;
        result |= child->SetProgress(progress, context);
        flags.SetTo(1, child->IsFinished(), 0);
        flags.SetTo(2, child->flags.True(2), 0);
        return result;
    }
    virtual float GetProgress();
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual CAnimEvaluator* GetPrimary() { return child->GetPrimary(); }
    virtual float GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    ::NRadEngine::CEvaluator * Child() const;
    virtual void SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { child->SetLooping(a); }
    virtual void ResetDeltaTransform() { child->ResetDeltaTransform(); }
    virtual void AdjustDeltaTransform(const CTransfQ &trans) {
        deltatransform.Prepend(trans);
        CEvaluator *c = child;
        c->AdjustDeltaTransform(trans);
    }
    virtual unsigned Looping() const { return child->Looping(); }
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
    __int64 CurUTime() const;
    __int64 UDuration() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimClockEvaluator) == 112, "sizeof NRadEngine::CAnimClockEvaluator");
static_assert(offsetof(::NRadEngine::CAnimClockEvaluator, name) == 80, "offsetof NRadEngine::CAnimClockEvaluator::name");
static_assert(offsetof(::NRadEngine::CAnimClockEvaluator, curutime) == 88, "offsetof NRadEngine::CAnimClockEvaluator::curutime");
static_assert(offsetof(::NRadEngine::CAnimClockEvaluator, uduration) == 96, "offsetof NRadEngine::CAnimClockEvaluator::uduration");
static_assert(offsetof(::NRadEngine::CAnimClockEvaluator, child) == 104, "offsetof NRadEngine::CAnimClockEvaluator::child");

namespace NRadEngine {
}

inline float NRadEngine::CAnimClockEvaluator::GetProgress() { return child->GetProgress(); }

namespace NRadEngine {
}

namespace NRadEngine {
inline EEvalType CAnimClockEvaluator::EvaluatorType() const { return (EEvalType)12; }
inline unsigned __int64 CAnimClockEvaluator::UpdateBlendedUDuration(unsigned& a) { return effectiveuduration = child->UpdateBlendedUDuration(a); }
}
