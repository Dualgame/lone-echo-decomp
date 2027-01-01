#pragma once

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
class CScaleEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    float blendamount;
    unsigned int pad;
    ::NRadEngine::CRange scalerange;
    ::NRadEngine::CBlender * blend;
    ::NRadEngine::CEvaluator * child;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CScaleEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CScaleEvaluator();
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
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned int Looping() const;
    virtual void SetFlag(unsigned int, unsigned int);
    float BlendAmount() const;
    ::NRadEngine::CRange ScaleRange() const;
};
}
static_assert(sizeof(::NRadEngine::CScaleEvaluator) == 120, "sizeof NRadEngine::CScaleEvaluator");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, name) == 80, "offsetof NRadEngine::CScaleEvaluator::name");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, blendamount) == 88, "offsetof NRadEngine::CScaleEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, pad) == 92, "offsetof NRadEngine::CScaleEvaluator::pad");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, scalerange) == 96, "offsetof NRadEngine::CScaleEvaluator::scalerange");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, blend) == 104, "offsetof NRadEngine::CScaleEvaluator::blend");
static_assert(offsetof(::NRadEngine::CScaleEvaluator, child) == 112, "offsetof NRadEngine::CScaleEvaluator::child");

namespace NRadEngine {
inline CScaleEvaluator::~CScaleEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
inline EEvalType CScaleEvaluator::EvaluatorType() const { return (EEvalType)4; }
inline CAnimEvaluator* CScaleEvaluator::GetPrimary() { return child->GetPrimary(); }
inline float CScaleEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
inline void CScaleEvaluator::SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
inline void CScaleEvaluator::SetLooping(unsigned a) { child->SetLooping(a); }
inline void CScaleEvaluator::ResetDeltaTransform() { child->ResetDeltaTransform(); }
inline void CScaleEvaluator::AdjustDeltaTransform(const CTransfQ &trans)
{
    deltatransform.Prepend(trans);
    child->AdjustDeltaTransform(trans);
}
inline unsigned CScaleEvaluator::Looping() const { return child->Looping(); }
inline void CScaleEvaluator::SetFlag(unsigned int f, unsigned int on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
}
