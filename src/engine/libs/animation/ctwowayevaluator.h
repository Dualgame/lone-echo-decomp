#pragma once

#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { enum EAnimBlendMode : int; }
namespace NRadEngine { struct SEvalMask; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine {
class CTwoWayEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::EAnimBlendMode mode;
    float blendamount;
    ::NRadEngine::CBlender * blend;
    ::NRadEngine::CEvaluator * lhs;
    ::NRadEngine::CEvaluator * rhs;
    unsigned int primchildidx;
    unsigned int pad;
    ::NRadEngine::CAnimSampleMask samplemask;
    ::NRadEngine::CAnimSampleMask refsamplemask;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { if (mode == 0) return (EEvalType)7; return (EEvalType)9; }
    CTwoWayEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CTwoWayEvaluator();
    void Initialize(::NRadEngine::CBlender *, ::NRadEngine::EAnimBlendMode, ::NRadEngine::CEvaluator *, ::NRadEngine::CEvaluator *, const ::NRadEngine::SEvalMask &, ::NRadEngine::CSymbol64, unsigned int, const ::NRadEngine::CSkeletonData &, char *, char *);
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
        return blendamount < 0.5f ? lhs->GetPrimary() : rhs->GetPrimary();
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
    void SetBlender(::NRadEngine::CBlender *);
    const ::NRadEngine::CAnimSampleMask & Mask() const;
    ::NRadEngine::CEvaluator * Left() const;
    ::NRadEngine::CEvaluator * Right() const;
    float BlendAmount() const;
    ::NRadEngine::EAnimBlendMode BlendMode() const;
};
}
static_assert(sizeof(::NRadEngine::CTwoWayEvaluator) == 480, "sizeof NRadEngine::CTwoWayEvaluator");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, name) == 80, "offsetof NRadEngine::CTwoWayEvaluator::name");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, mode) == 88, "offsetof NRadEngine::CTwoWayEvaluator::mode");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, blendamount) == 92, "offsetof NRadEngine::CTwoWayEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, blend) == 96, "offsetof NRadEngine::CTwoWayEvaluator::blend");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, lhs) == 104, "offsetof NRadEngine::CTwoWayEvaluator::lhs");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, rhs) == 112, "offsetof NRadEngine::CTwoWayEvaluator::rhs");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, primchildidx) == 120, "offsetof NRadEngine::CTwoWayEvaluator::primchildidx");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, pad) == 124, "offsetof NRadEngine::CTwoWayEvaluator::pad");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, samplemask) == 128, "offsetof NRadEngine::CTwoWayEvaluator::samplemask");
static_assert(offsetof(::NRadEngine::CTwoWayEvaluator, refsamplemask) == 304, "offsetof NRadEngine::CTwoWayEvaluator::refsamplemask");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}
