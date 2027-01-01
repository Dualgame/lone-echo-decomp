#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CTwistJointEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 twistinjointname;
    ::NRadEngine::CSymbol64 twistoutjoint1name;
    ::NRadEngine::CSymbol64 twistoutjoint2name;
    ::NRadEngine::CBlender * twistblend;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CAnimBindings * bindings;
    ::NRadEngine::C3Vector twistinaxis;
    ::NRadEngine::C3Vector twistoutaxis1;
    ::NRadEngine::C3Vector twistoutaxis2;
    float twistoutweight1;
    float twistoutweight2;
    unsigned int twistinjoint;
    unsigned int twistoutjoint1;
    unsigned int twistoutjoint2;
    float twistblendval;
    float lasthemisphere;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CTwistJointEvaluator(const CEvaluatorInit &init)
        : CEvaluator(init), name(kEmptySymbol), twistinjointname(kEmptySymbol), twistoutjoint1name(kEmptySymbol), twistoutjoint2name(kEmptySymbol), twistblend(nullptr), child(nullptr),
          bindings(nullptr), twistinaxis(0.0f), twistoutaxis1(0.0f), twistoutaxis2(0.0f), twistoutweight1(0.0f), twistoutweight2(0.0f), twistinjoint(0xffffffff), twistoutjoint1(0xffffffff),
          twistoutjoint2(0xffffffff) {}
    virtual ~CTwistJointEvaluator();
    int Initialize(::NRadEngine::CAnimBindings &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, float, ::NRadEngine::CBlender *, ::NRadEngine::CEvaluator *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress() { return child->GetProgress(); }
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned& a) { return child->UpdateBlendedUDuration(a); }
    virtual CAnimEvaluator* GetPrimary() { return child->GetPrimary(); }
    virtual float GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
    virtual void ShutdownAnimationTriggers() { if (child) child->ShutdownAnimationTriggers(); }
    virtual CEvaluator* Child(unsigned __int64 i) { return i == 0 ? child : 0; }
    virtual ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CSymbol64 TwistInJoint() const;
    ::NRadEngine::CSymbol64 TwistOutJoint1() const;
    float TwistOutWeight1() const;
    ::NRadEngine::CSymbol64 TwistOutJoint2() const;
    float TwistOutWeight2() const;
    virtual void SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { child->SetLooping(a); }
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned int flag, unsigned int on) {
        CEvaluator::SetFlag(flag, on);
        if (child)
            child->SetFlag(flag, on);
    }
};
}
static_assert(sizeof(::NRadEngine::CTwistJointEvaluator) == 200, "sizeof NRadEngine::CTwistJointEvaluator");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, name) == 80, "offsetof NRadEngine::CTwistJointEvaluator::name");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistinjointname) == 88, "offsetof NRadEngine::CTwistJointEvaluator::twistinjointname");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutjoint1name) == 96, "offsetof NRadEngine::CTwistJointEvaluator::twistoutjoint1name");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutjoint2name) == 104, "offsetof NRadEngine::CTwistJointEvaluator::twistoutjoint2name");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistblend) == 112, "offsetof NRadEngine::CTwistJointEvaluator::twistblend");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, child) == 120, "offsetof NRadEngine::CTwistJointEvaluator::child");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, bindings) == 128, "offsetof NRadEngine::CTwistJointEvaluator::bindings");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistinaxis) == 136, "offsetof NRadEngine::CTwistJointEvaluator::twistinaxis");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutaxis1) == 148, "offsetof NRadEngine::CTwistJointEvaluator::twistoutaxis1");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutaxis2) == 160, "offsetof NRadEngine::CTwistJointEvaluator::twistoutaxis2");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutweight1) == 172, "offsetof NRadEngine::CTwistJointEvaluator::twistoutweight1");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutweight2) == 176, "offsetof NRadEngine::CTwistJointEvaluator::twistoutweight2");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistinjoint) == 180, "offsetof NRadEngine::CTwistJointEvaluator::twistinjoint");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutjoint1) == 184, "offsetof NRadEngine::CTwistJointEvaluator::twistoutjoint1");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistoutjoint2) == 188, "offsetof NRadEngine::CTwistJointEvaluator::twistoutjoint2");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, twistblendval) == 192, "offsetof NRadEngine::CTwistJointEvaluator::twistblendval");
static_assert(offsetof(::NRadEngine::CTwistJointEvaluator, lasthemisphere) == 196, "offsetof NRadEngine::CTwistJointEvaluator::lasthemisphere");

namespace NRadEngine {
}

#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CTwistJointEvaluator::Name() const { return name; }
}

namespace NRadEngine {
inline EEvalType CTwistJointEvaluator::EvaluatorType() const { return (EEvalType)16; }
}
