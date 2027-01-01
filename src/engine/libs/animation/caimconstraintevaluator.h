#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SAimConstraintData; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CAimConstraintEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CTableXT<::NRadEngine::SAimConstraintData> constraints;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)17; }
    CAimConstraintEvaluator(const CEvaluatorInit &init, unsigned __int64 numconstraints)
        : CEvaluator(init), constraints(CMemParmsT<unsigned __int64>(numconstraints, 0)), name(kEmptySymbol), child(nullptr) {}
    virtual ~CAimConstraintEvaluator();
    int Initialize(const ::NRadEngine::CTableXT<::NRadEngine::SAimConstraintData> &, ::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress() { if (child) return child->GetProgress(); return 0.0f; }
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned& a) { if (child) return child->UpdateBlendedUDuration(a); return 0; }
    virtual CAnimEvaluator* GetPrimary() { if (child) return child->GetPrimary(); return 0; }
    virtual float GetBlendedPhaseLength(unsigned __int64 a) { if (child) return child->GetBlendedPhaseLength(a); return 0.0f; }
    virtual void ShutdownAnimationTriggers() { if (child) child->ShutdownAnimationTriggers(); }
    virtual CEvaluator* Child(unsigned __int64 i) { return i == 0 ? child : 0; }
    virtual CSymbol64 Name() const { return name; }
    const ::NRadEngine::CTableXT<::NRadEngine::SAimConstraintData> & Constraints() const;
    virtual void SetCurrentUTime(__int64 a) { if (child) child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { if (child) child->SetLooping(a); }
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); if (child) child->SetFlag(f, on); }
};
}
static_assert(sizeof(::NRadEngine::CAimConstraintEvaluator) == 152, "sizeof NRadEngine::CAimConstraintEvaluator");
static_assert(offsetof(::NRadEngine::CAimConstraintEvaluator, constraints) == 80, "offsetof NRadEngine::CAimConstraintEvaluator::constraints");
static_assert(offsetof(::NRadEngine::CAimConstraintEvaluator, name) == 136, "offsetof NRadEngine::CAimConstraintEvaluator::name");
static_assert(offsetof(::NRadEngine::CAimConstraintEvaluator, child) == 144, "offsetof NRadEngine::CAimConstraintEvaluator::child");

namespace NRadEngine {
}

#include "animation/data/animtreetypes.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
