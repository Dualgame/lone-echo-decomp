#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { struct SMultiplexPick; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SEvaluatorEnvironment; }
namespace NRadEngine {
class CMultiplexEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CEvaluator * child;
    float pickvalue;
    float pickrangemin;
    float pickrangemax;
    ::NRadEngine::SPad<4> pad;
protected:
    static unsigned __int64 PickChildBlenderRange(float, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &, float &, float &);
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CMultiplexEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CMultiplexEvaluator();
    void Initialize(::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64, float, float, float);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual CAnimEvaluator* GetPrimary() { return child->GetPrimary(); }
    virtual float GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 Name() const;
    float PickValue() const;
    float PickRatio() const;
    float PickRangeMid() const;
    float PickMidDeviation() const;
    virtual void SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { child->SetLooping(a); }
    virtual void ResetDeltaTransform() { child->ResetDeltaTransform(); }
    virtual void AdjustDeltaTransform(const CTransfQ &trans) {
        deltatransform.Prepend(trans);
        child->AdjustDeltaTransform(trans);
    }
    virtual unsigned Looping() const { return child->Looping(); }
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
    static unsigned __int64 PickChildRandom(unsigned __int64, ::NRadEngine::SEvaluatorEnvironment *);
    static unsigned __int64 PickChildRandom(float &, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &, ::NRadEngine::SEvaluatorEnvironment *);
    static unsigned __int64 PickChildBlenderExact(float);
    static unsigned __int64 PickChildBlenderRangeClamp(float, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &, float &, float &);
    static unsigned __int64 PickChildBlenderRangeWrap(float, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &, float &, float &);
    static unsigned __int64 PickChildFlagsEqual(float, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &);
    static unsigned __int64 PickChildFlagsMask(float, const ::NRadEngine::CTable<::NRadEngine::SMultiplexPick> &);
};
}
static_assert(sizeof(::NRadEngine::CMultiplexEvaluator) == 112, "sizeof NRadEngine::CMultiplexEvaluator");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, name) == 80, "offsetof NRadEngine::CMultiplexEvaluator::name");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, child) == 88, "offsetof NRadEngine::CMultiplexEvaluator::child");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, pickvalue) == 96, "offsetof NRadEngine::CMultiplexEvaluator::pickvalue");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, pickrangemin) == 100, "offsetof NRadEngine::CMultiplexEvaluator::pickrangemin");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, pickrangemax) == 104, "offsetof NRadEngine::CMultiplexEvaluator::pickrangemax");
static_assert(offsetof(::NRadEngine::CMultiplexEvaluator, pad) == 108, "offsetof NRadEngine::CMultiplexEvaluator::pad");

namespace NRadEngine {
inline EEvalType CMultiplexEvaluator::EvaluatorType() const { return static_cast<EEvalType>(11); }
}

namespace NRadEngine {
inline CMultiplexEvaluator::~CMultiplexEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CMultiplexEvaluator::Name() const { return name; }
}
