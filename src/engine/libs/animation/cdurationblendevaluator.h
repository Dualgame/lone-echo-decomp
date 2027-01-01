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
class CDurationBlendEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CEvaluator * lhs;
    ::NRadEngine::CEvaluator * rhs;
    __int64 utime;
    __int64 udur;
    float udurinv;
    float blendamount;
    unsigned int primchildidx;
    unsigned int pad;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)21; }
    CDurationBlendEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CDurationBlendEvaluator();
    void Initialize(::NRadEngine::CEvaluator *, ::NRadEngine::CEvaluator *, __int64, ::NRadEngine::CSymbol64, unsigned int);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual CAnimEvaluator *GetPrimary() {
        if (primchildidx != 0xffffffff)
            return Child(primchildidx)->GetPrimary();
        return blendamount < 0.499999881f ? lhs->GetPrimary() : rhs->GetPrimary();
    }
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64 t) { lhs->SetCurrentUTime(t); rhs->SetCurrentUTime(t); }
    virtual void SetLooping(unsigned int on) { lhs->SetLooping(on); rhs->SetLooping(on); }
    virtual void ResetDeltaTransform() { lhs->ResetDeltaTransform(); rhs->ResetDeltaTransform(); }
    virtual void AdjustDeltaTransform(const CTransfQ &t) {
        deltatransform.Prepend(t);
        lhs->AdjustDeltaTransform(t);
        rhs->AdjustDeltaTransform(t);
    }
    virtual unsigned int Looping() const { return lhs->Looping() || rhs->Looping(); }
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); lhs->SetFlag(f, on); rhs->SetFlag(f, on); }
    ::NRadEngine::CEvaluator * Left() const;
    ::NRadEngine::CEvaluator * Right() const;
    float BlendAmount() const;
};
}
static_assert(sizeof(::NRadEngine::CDurationBlendEvaluator) == 136, "sizeof NRadEngine::CDurationBlendEvaluator");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, name) == 80, "offsetof NRadEngine::CDurationBlendEvaluator::name");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, lhs) == 88, "offsetof NRadEngine::CDurationBlendEvaluator::lhs");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, rhs) == 96, "offsetof NRadEngine::CDurationBlendEvaluator::rhs");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, utime) == 104, "offsetof NRadEngine::CDurationBlendEvaluator::utime");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, udur) == 112, "offsetof NRadEngine::CDurationBlendEvaluator::udur");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, udurinv) == 120, "offsetof NRadEngine::CDurationBlendEvaluator::udurinv");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, blendamount) == 124, "offsetof NRadEngine::CDurationBlendEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, primchildidx) == 128, "offsetof NRadEngine::CDurationBlendEvaluator::primchildidx");
static_assert(offsetof(::NRadEngine::CDurationBlendEvaluator, pad) == 132, "offsetof NRadEngine::CDurationBlendEvaluator::pad");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CDurationBlendEvaluator::~CDurationBlendEvaluator() {
    lhs->~CEvaluator();
    rhs->~CEvaluator();
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}
