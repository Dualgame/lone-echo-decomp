#pragma once
#include "animation/data/animtreetypes.h"
#include "animation/cevaluatorlookups.h"

#include "engine/libs/animation/canimevaluator.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { struct SPhaseData; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine {
class CPhaseAnimEvaluator : public ::NRadEngine::CAnimEvaluator {
public:
    struct SPhaseDataCompare {
    public:
        static __int64 Compare(const ::NRadEngine::SPhaseData &, const float &);
    };
    unsigned __int64 curphaseidx;
    float progcorrect;
    float pad;
    ::NRadEngine::CTable<::NRadEngine::SPhaseData> animphases;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)22; }
    virtual void AddToLookup()
    {
        if (!init.shareddata || !init.shareddata->evallookups)
            return;
        if (!flags.False(0x40))
            return;
        if (name == kEmptySymbol)
            return;
        init.shareddata->evallookups->AddEvaluator(name, this, EvaluatorType(), init.parenttree);
        flags.Set(0x40);
    }
    virtual void RemoveFromLookup()
    {
        if (init.shareddata && init.shareddata->evallookups && flags.True(0x40) && name != kEmptySymbol) {
            init.shareddata->evallookups->RemoveEvaluator(name, this, EvaluatorType());
            flags.Clear(0x40);
        }
    }
    virtual ::NRadEngine::CSymbol64 Name();
    CPhaseAnimEvaluator(const CEvaluatorInit &init_)
        : CAnimEvaluator(init_)
        , curphaseidx(0)
        , progcorrect(0.0f)
        , animphases(CMemParmsT<unsigned __int64>(0, 0x20))
    {
    }
    virtual ~CPhaseAnimEvaluator() { RemoveFromLookup(); }
    int Initialize(::NRadEngine::CSymbol64, const ::NRadEngine::CSkeletonData &, ::NRadEngine::CSymbol64, const char *, unsigned __int64);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual float GetBlendedPhaseLength(unsigned __int64);
    unsigned __int64 CurPhaseIdx() const;
    unsigned __int64 CurPhaseNum() const;
    unsigned int InPhaseMode() const;
    unsigned int NoAdvanceUTime() const;
    void SetInPhaseMode(unsigned int);
    void SetNoAdvanceUTime(unsigned int);
    unsigned __int64 AdvancePhase(unsigned __int64, unsigned int);
    void SetPhaseByAnimProgress(float);
    void SetPhaseByNum(unsigned __int64);
    unsigned __int64 GetPhaseIdxByAnimProgress();
    unsigned __int64 GetPhaseIdxByAnimProgress(float) const;
    float GetPhaseProgressByAnimProgress();
    unsigned __int64 GetPhaseIdxByNum(unsigned __int64) const;
    unsigned __int64 GetPhaseNumByIdx(unsigned __int64) const;
    const ::NRadEngine::SPhaseData & GetPhaseByIdx(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPhaseAnimEvaluator) == 408, "sizeof NRadEngine::CPhaseAnimEvaluator");
static_assert(offsetof(::NRadEngine::CPhaseAnimEvaluator, curphaseidx) == 336, "offsetof NRadEngine::CPhaseAnimEvaluator::curphaseidx");
static_assert(offsetof(::NRadEngine::CPhaseAnimEvaluator, progcorrect) == 344, "offsetof NRadEngine::CPhaseAnimEvaluator::progcorrect");
static_assert(offsetof(::NRadEngine::CPhaseAnimEvaluator, pad) == 348, "offsetof NRadEngine::CPhaseAnimEvaluator::pad");
static_assert(offsetof(::NRadEngine::CPhaseAnimEvaluator, animphases) == 352, "offsetof NRadEngine::CPhaseAnimEvaluator::animphases");
static_assert(sizeof(::NRadEngine::CPhaseAnimEvaluator::SPhaseDataCompare) == 1, "sizeof NRadEngine::CPhaseAnimEvaluator::SPhaseDataCompare");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/animation/data/animtypes.h"
namespace NRadEngine {
inline unsigned int CPhaseAnimEvaluator::IsType(CEvaluator *eval) { return eval->EvaluatorType() == eEvalTypePhaseAnim; }
inline unsigned int CPhaseAnimEvaluator::InPhaseMode() const { return flags.True(0x8000); }
inline unsigned __int64 CPhaseAnimEvaluator::CurPhaseNum() const {
    RAD_ASSERT(InPhaseMode());
    RAD_ASSERT(curphaseidx < animphases.Used());
    return animphases[curphaseidx].phasenum;
}
}

namespace NRadEngine {
inline void CPhaseAnimEvaluator::SetInPhaseMode(unsigned int inphasemode) {
    if (flags.False(0x8000) && inphasemode)
        SetPhaseByAnimProgress(GetProgress());
    flags.SetTo(0x8000, inphasemode);
}
inline void CPhaseAnimEvaluator::SetNoAdvanceUTime(unsigned int noadvance) { flags.SetTo(0x10000, noadvance); }
}

inline __int64 NRadEngine::CPhaseAnimEvaluator::SPhaseDataCompare::Compare(const SPhaseData &l, const float &r) { return l.progfin <= r ? -1 : (l.progfin > r ? 1 : 0); }

namespace NRadEngine {
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CPhaseAnimEvaluator::Name() { return name; }
}

namespace NRadEngine {
}
