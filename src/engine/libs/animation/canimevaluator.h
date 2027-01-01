#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/animation/data/canimdata.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct SAnimSampleContext; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CAnimEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animname;
    ::NRadEngine::CLinkedList<::NRadEngine::CAnimTrigger> triggers;
    const ::NRadEngine::CAnimData * animdata;
    ::NRadEngine::CTable<unsigned short> framehints;
    ::NRadEngine::CTransfQ cachedobjtransform;
    __int64 cachedutime;
    __int64 utime;
    __int64 previousutime;
    __int64 overrideendutime;
    const ::NRadEngine::CSkeletonData * skeleton;
    unsigned __int64 rig;
    unsigned int usagediffs[14];
    unsigned int deltajoint;
    unsigned int deltajointchnlidx;
    int numcompleteloopsthisframe;
    ::NRadEngine::SPad<4> _pad;
protected:
    void SetTime(__int64, unsigned int, ::NRadEngine::SAnimUpdateContext &);
    int LoadAnimData();
    void BuildSampleContext(::NRadEngine::SAnimSampleContext &);
    void CleanupAnimData();
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CAnimEvaluator(const CEvaluatorInit &init_) :
        CEvaluator(init_),
        name(-1LL),
        animname(kEmptySymbol),
        triggers(),
        animdata(0),
        framehints(),
        cachedobjtransform(C3Vector(0.0f), CQuaternion(), 1.0f),
        cachedutime(0),
        utime(0),
        previousutime(0),
        overrideendutime(0),
        skeleton(0),
        rig(0xffffffffu),
        deltajoint(-1),
        numcompleteloopsthisframe(0),
        _pad(0)
    {
        flags.Clear(0x400);
        flags.Set(0x200);
        flags.Clear(0x800);
        flags.Clear(0x1000);
    }
    virtual ~CAnimEvaluator();
    virtual int Initialize(::NRadEngine::CSymbol64, const ::NRadEngine::CSkeletonData &, ::NRadEngine::CSymbol64);
    void BindAnimationTrigger(::NRadEngine::CAnimTrigger *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress() {
        __int64 uduration = UDuration();
        if (uduration == 0)
            return 1.0f;
        return (float)utime / (float)uduration;
    }
    virtual unsigned int SetOverrideEndTime(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &reeval)
    {
        effectiveuduration = UDuration();
        return effectiveuduration;
    }
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64 a) {
        SAnimUpdateContext c;
        c.triggers = 0;
        c.realelapsed = 0;
        SetTime(a, 1, c);
    }
    virtual void SetLooping(unsigned a) { if (a) flags.flags[0] |= 0x200; else flags.flags[0] &= ~0x200u; }
    virtual void SetNeverFinish(unsigned a) { if (a) flags.flags[0] |= 0x1000; else flags.flags[0] &= ~0x1000u; }
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    void SetNoSelfUpdate(unsigned int);
    virtual __int64 CurrentUTime() const { return utime; }
    virtual __int64 UDuration() const;
    __int64 UOverflow() const;
    unsigned int InterpolationEnabled() const;
    virtual unsigned Looping() const { return (flags.flags[0] >> 9) & 1; }
    virtual unsigned NeverFinish() const { return (flags.flags[0] >> 12) & 1; }
    void EnableInterpolation();
    void DisableInterpolation();
    virtual ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CSymbol64 AnimName() const;
    unsigned int HasJustLooped() const;
    unsigned int NoSelfUpdate() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimEvaluator) == 336, "sizeof NRadEngine::CAnimEvaluator");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, name) == 80, "offsetof NRadEngine::CAnimEvaluator::name");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, animname) == 88, "offsetof NRadEngine::CAnimEvaluator::animname");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, triggers) == 96, "offsetof NRadEngine::CAnimEvaluator::triggers");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, animdata) == 120, "offsetof NRadEngine::CAnimEvaluator::animdata");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, framehints) == 128, "offsetof NRadEngine::CAnimEvaluator::framehints");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, cachedobjtransform) == 184, "offsetof NRadEngine::CAnimEvaluator::cachedobjtransform");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, cachedutime) == 216, "offsetof NRadEngine::CAnimEvaluator::cachedutime");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, utime) == 224, "offsetof NRadEngine::CAnimEvaluator::utime");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, previousutime) == 232, "offsetof NRadEngine::CAnimEvaluator::previousutime");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, overrideendutime) == 240, "offsetof NRadEngine::CAnimEvaluator::overrideendutime");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, skeleton) == 248, "offsetof NRadEngine::CAnimEvaluator::skeleton");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, rig) == 256, "offsetof NRadEngine::CAnimEvaluator::rig");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, usagediffs) == 264, "offsetof NRadEngine::CAnimEvaluator::usagediffs");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, deltajoint) == 320, "offsetof NRadEngine::CAnimEvaluator::deltajoint");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, deltajointchnlidx) == 324, "offsetof NRadEngine::CAnimEvaluator::deltajointchnlidx");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, numcompleteloopsthisframe) == 328, "offsetof NRadEngine::CAnimEvaluator::numcompleteloopsthisframe");
static_assert(offsetof(::NRadEngine::CAnimEvaluator, _pad) == 332, "offsetof NRadEngine::CAnimEvaluator::_pad");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CAnimEvaluator::InterpolationEnabled() const { return flags.False(0x100); }
}

#include "animation/canimtrigger.h"
namespace NRadEngine {
inline void CAnimEvaluator::BindAnimationTrigger(CAnimTrigger *trigger) {
    triggers.InsertAtEnd(trigger);
    trigger->SetAnimation(this);
}
}

namespace NRadEngine {
inline CAnimEvaluator *CAnimEvaluator::GetPrimary() { return this; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CAnimEvaluator::Name() const { return name; }
inline EEvalType CAnimEvaluator::EvaluatorType() const { return (EEvalType)1; }
inline __int64 CAnimEvaluator::UDuration() const { return animdata->uduration; }
}
