#pragma once

#include "engine/libs/animation/canimphysics.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CPhysicsEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    float progress;
    float blendoverrideamount;
    float overridevalueamount;
    unsigned int pad;
    ::NRadEngine::CBlender * blendoverride;
    ::NRadEngine::CBlender * overridevalue;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CPhTarget physskel;
    ::NRadEngine::CPersistentAnimPose cache;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CPhysicsEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CPhysicsEvaluator();
    void Initialize(::NRadEngine::CBlender *, ::NRadEngine::CBlender *, ::NRadEngine::CEvaluator *, ::NRadEngine::CSymbol64, const ::NRadEngine::CSkeletonData &);
    void AttachPhysics(::NRadEngine::CPhTarget);
    void RecachePose(const ::NRadEngine::CAnimPose &);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual CAnimEvaluator *GetPrimary() {
        if (child)
            child->GetPrimary();
        return 0;
    }
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64 a) { if (child) child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { if (child) child->SetLooping(a); }
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned Looping() const { if (child) return child->Looping(); return 0; }
    virtual void SetFlag(unsigned int, unsigned int);
    virtual ::NRadEngine::CSymbol64 Name() const;
    void SetBlendOverride(::NRadEngine::CBlender *);
    void SetOverrideValue(::NRadEngine::CBlender *);
    void SetUseCache(unsigned int);
    float BlendOverrideAmount() const;
    float OverrideValueAmount() const;
};
}
static_assert(sizeof(::NRadEngine::CPhysicsEvaluator) == 400, "sizeof NRadEngine::CPhysicsEvaluator");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, name) == 80, "offsetof NRadEngine::CPhysicsEvaluator::name");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, progress) == 88, "offsetof NRadEngine::CPhysicsEvaluator::progress");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, blendoverrideamount) == 92, "offsetof NRadEngine::CPhysicsEvaluator::blendoverrideamount");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, overridevalueamount) == 96, "offsetof NRadEngine::CPhysicsEvaluator::overridevalueamount");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, pad) == 100, "offsetof NRadEngine::CPhysicsEvaluator::pad");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, blendoverride) == 104, "offsetof NRadEngine::CPhysicsEvaluator::blendoverride");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, overridevalue) == 112, "offsetof NRadEngine::CPhysicsEvaluator::overridevalue");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, child) == 120, "offsetof NRadEngine::CPhysicsEvaluator::child");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, physskel) == 128, "offsetof NRadEngine::CPhysicsEvaluator::physskel");
static_assert(offsetof(::NRadEngine::CPhysicsEvaluator, cache) == 152, "offsetof NRadEngine::CPhysicsEvaluator::cache");

namespace NRadEngine {
inline CSymbol64 CPhysicsEvaluator::Name() const { return name; }
}

namespace NRadEngine {
inline void CPhysicsEvaluator::SetFlag(unsigned int flag, unsigned int on) {
    CEvaluator::SetFlag(flag, on);
    if (child)
        child->SetFlag(flag, on);
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline EEvalType CPhysicsEvaluator::EvaluatorType() const { return (EEvalType)2; }
inline float CPhysicsEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
inline void CPhysicsEvaluator::ResetDeltaTransform() { if (child) child->ResetDeltaTransform(); }
inline void CPhysicsEvaluator::AdjustDeltaTransform(const CTransfQ& a) { if (child) child->AdjustDeltaTransform(a); }
}
