#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CTwoBoneIKEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 joint1name;
    ::NRadEngine::CSymbol64 joint2name;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CBlender * endeffector;
    ::NRadEngine::CBlender * polevector;
    ::NRadEngine::CBlender * ikblend;
    ::NRadEngine::CBlender * oriblend;
    float ikblendval;
    float oriblendval;
    unsigned int joint1parent;
    unsigned int joint1;
    unsigned int joint2;
    unsigned int _pad;
protected:
    void CacheInternalState(const ::NRadEngine::CSkeletonData &);
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)14; }
    CTwoBoneIKEvaluator(const CEvaluatorInit &i)
        : CEvaluator(i), name(), joint1name(), joint2name(), child(0), endeffector(0), ikblend(0), oriblend(0), ikblendval(0), oriblendval(0) {
        joint1parent = 0xffffffff;
        joint1 = 0xffffffff;
        joint2 = 0xffffffff;
    }
    virtual ~CTwoBoneIKEvaluator();
    int Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CBlender *, ::NRadEngine::CBlender *, ::NRadEngine::CBlender *, ::NRadEngine::CBlender *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress() { return child->GetProgress(); }
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned& a) { return child->UpdateBlendedUDuration(a); }
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 Name() const;
    float IKBlend() const;
    float OriBlend() const;
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); if (child) child->SetFlag(f, on); }
};
}
static_assert(sizeof(::NRadEngine::CTwoBoneIKEvaluator) == 168, "sizeof NRadEngine::CTwoBoneIKEvaluator");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, name) == 80, "offsetof NRadEngine::CTwoBoneIKEvaluator::name");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, joint1name) == 88, "offsetof NRadEngine::CTwoBoneIKEvaluator::joint1name");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, joint2name) == 96, "offsetof NRadEngine::CTwoBoneIKEvaluator::joint2name");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, child) == 104, "offsetof NRadEngine::CTwoBoneIKEvaluator::child");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, endeffector) == 112, "offsetof NRadEngine::CTwoBoneIKEvaluator::endeffector");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, polevector) == 120, "offsetof NRadEngine::CTwoBoneIKEvaluator::polevector");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, ikblend) == 128, "offsetof NRadEngine::CTwoBoneIKEvaluator::ikblend");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, oriblend) == 136, "offsetof NRadEngine::CTwoBoneIKEvaluator::oriblend");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, ikblendval) == 144, "offsetof NRadEngine::CTwoBoneIKEvaluator::ikblendval");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, oriblendval) == 148, "offsetof NRadEngine::CTwoBoneIKEvaluator::oriblendval");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, joint1parent) == 152, "offsetof NRadEngine::CTwoBoneIKEvaluator::joint1parent");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, joint1) == 156, "offsetof NRadEngine::CTwoBoneIKEvaluator::joint1");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, joint2) == 160, "offsetof NRadEngine::CTwoBoneIKEvaluator::joint2");
static_assert(offsetof(::NRadEngine::CTwoBoneIKEvaluator, _pad) == 164, "offsetof NRadEngine::CTwoBoneIKEvaluator::_pad");

namespace NRadEngine {
inline CAnimEvaluator* CTwoBoneIKEvaluator::GetPrimary() { return child->GetPrimary(); }
inline void CTwoBoneIKEvaluator::SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
inline void CTwoBoneIKEvaluator::SetLooping(unsigned a) { child->SetLooping(a); }
inline CSymbol64 CTwoBoneIKEvaluator::Name() const { return name; }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}
