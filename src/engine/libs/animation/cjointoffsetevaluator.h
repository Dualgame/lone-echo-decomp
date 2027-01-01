#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
#include "animation/cevaluatorlookups.h"
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CJointOffsetEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 jointname;
    ::NRadEngine::CSymbol64 offsetjointname;
    ::NRadEngine::CSymbol64 outblendername;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CBlender * offseteffector;
    ::NRadEngine::CBlender * outblender;
    ::NRadEngine::CAnimBindings * bindings;
    unsigned int joint;
    unsigned int offsetjoint;
    ::NRadEngine::CTransfQ staticoffset;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)15; }
    virtual void AddToLookup()
    {
        if (!init.shareddata)
            return;
        if (!init.shareddata->evallookups)
            return;
        if (!flags.False(0x40))
            return;
        if (name == kEmptySymbol)
            return;
        init.shareddata->evallookups->AddEvaluator(name, this, EvaluatorType(), init.parenttree);
        flags.Set(0x40, 0);
    }
    virtual void RemoveFromLookup()
    {
        if (!init.shareddata)
            return;
        if (!init.shareddata->evallookups)
            return;
        if (!flags.True(0x40))
            return;
        if (name == kEmptySymbol)
            return;
        init.shareddata->evallookups->RemoveEvaluator(name, this, EvaluatorType());
        flags.Clear(0x40, 0);
    }
    virtual ::NRadEngine::CSymbol64 Name();
    virtual ::NRadEngine::CSymbol64 Name() const;
    CJointOffsetEvaluator(const CEvaluatorInit &init)
        : CEvaluator(init), name(kEmptySymbol), jointname(kEmptySymbol), offsetjointname(kEmptySymbol), outblendername(), child(nullptr), offseteffector(nullptr), bindings(nullptr),
          joint(0xffffffff), offsetjoint(0xffffffff), staticoffset(C3Vector(0.0f), CQuaternion()) {}
    virtual ~CJointOffsetEvaluator();
    int Initialize(::NRadEngine::CAnimBindings &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CBlender *);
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
    ::NRadEngine::CSymbol64 JointName() const;
    ::NRadEngine::CSymbol64 OffsetJointName() const;
    virtual void SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { child->SetLooping(a); }
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); if (child) child->SetFlag(f, on); }
    void SetStaticOffset(const ::NRadEngine::CTransfQ &);
    void ClearStaticOffset();
};
}
static_assert(sizeof(::NRadEngine::CJointOffsetEvaluator) == 184, "sizeof NRadEngine::CJointOffsetEvaluator");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, name) == 80, "offsetof NRadEngine::CJointOffsetEvaluator::name");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, jointname) == 88, "offsetof NRadEngine::CJointOffsetEvaluator::jointname");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, offsetjointname) == 96, "offsetof NRadEngine::CJointOffsetEvaluator::offsetjointname");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, outblendername) == 104, "offsetof NRadEngine::CJointOffsetEvaluator::outblendername");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, child) == 112, "offsetof NRadEngine::CJointOffsetEvaluator::child");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, offseteffector) == 120, "offsetof NRadEngine::CJointOffsetEvaluator::offseteffector");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, outblender) == 128, "offsetof NRadEngine::CJointOffsetEvaluator::outblender");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, bindings) == 136, "offsetof NRadEngine::CJointOffsetEvaluator::bindings");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, joint) == 144, "offsetof NRadEngine::CJointOffsetEvaluator::joint");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, offsetjoint) == 148, "offsetof NRadEngine::CJointOffsetEvaluator::offsetjoint");
static_assert(offsetof(::NRadEngine::CJointOffsetEvaluator, staticoffset) == 152, "offsetof NRadEngine::CJointOffsetEvaluator::staticoffset");

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
inline CSymbol64 CJointOffsetEvaluator::JointName() const { return jointname; }
inline CSymbol64 CJointOffsetEvaluator::OffsetJointName() const { return offsetjointname; }
inline void CJointOffsetEvaluator::SetStaticOffset(const CTransfQ &offset) {
    staticoffset = offset;
    flags.Set(0x100);
}
inline void CJointOffsetEvaluator::ClearStaticOffset() { flags.Clear(0x100, 0); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CJointOffsetEvaluator::Name() const { return name; }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CJointOffsetEvaluator::Name() { return name; }
}

namespace NRadEngine {
}

namespace NRadEngine {
}
