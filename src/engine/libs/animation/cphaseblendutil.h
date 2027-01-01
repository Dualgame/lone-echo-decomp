#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CPhaseAnimEvaluator; }
namespace NRadEngine { class CRootEvaluator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine {
class CPhaseBlendUtil {
public:
    unsigned __int64 numphases;
    unsigned __int64 iniphasenum;
    unsigned __int64 curphase;
    float blendprog;
    float iniphaseprog;
    float macrophaseprog;
    float macrophaseprogratio;
    __int64 uoverflow;
    unsigned int finished;
    ::NRadEngine::SPad<4> padding;
    unsigned __int64 blendtime;
    unsigned __int64 curtime;
protected:
    void UpdateBlendProg();
    static ::NRadEngine::CPhaseAnimEvaluator * GetPhaseEval(::NRadEngine::CRootEvaluator *, ::NRadEngine::CSymbol64);
public:
    CPhaseBlendUtil();
    virtual ~CPhaseBlendUtil();
    unsigned int Prepare(::NRadEngine::CRootEvaluator *, ::NRadEngine::CRootEvaluator *, ::NRadEngine::CSymbol64, ::NRadEngine::SAnimUpdateContext &, unsigned __int64, unsigned __int64);
    void Finalize(::NRadEngine::CRootEvaluator *, ::NRadEngine::CRootEvaluator *);
    void TimeStep(float, ::NRadEngine::CRootEvaluator *, ::NRadEngine::CRootEvaluator *, ::NRadEngine::SAnimUpdateContext &);
    void BlendTimeStep(float);
    static float GetPhaseDur(const unsigned __int64, const float, ::NRadEngine::CRootEvaluator *, ::NRadEngine::CRootEvaluator *);
    void SyncAdvancePhase(unsigned __int64);
    void SyncMacroPhaseProgress(float);
    unsigned int Finished() const;
    float BlendProg() const;
    __int64 UOverflow() const;
    static void AdvancePhase(::NRadEngine::CEvaluator *, unsigned __int64);
    static void SetInPhaseMode(::NRadEngine::CEvaluator *, unsigned int, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhaseBlendUtil) == 80, "sizeof NRadEngine::CPhaseBlendUtil");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, numphases) == 8, "offsetof NRadEngine::CPhaseBlendUtil::numphases");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, iniphasenum) == 16, "offsetof NRadEngine::CPhaseBlendUtil::iniphasenum");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, curphase) == 24, "offsetof NRadEngine::CPhaseBlendUtil::curphase");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, blendprog) == 32, "offsetof NRadEngine::CPhaseBlendUtil::blendprog");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, iniphaseprog) == 36, "offsetof NRadEngine::CPhaseBlendUtil::iniphaseprog");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, macrophaseprog) == 40, "offsetof NRadEngine::CPhaseBlendUtil::macrophaseprog");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, macrophaseprogratio) == 44, "offsetof NRadEngine::CPhaseBlendUtil::macrophaseprogratio");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, uoverflow) == 48, "offsetof NRadEngine::CPhaseBlendUtil::uoverflow");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, finished) == 56, "offsetof NRadEngine::CPhaseBlendUtil::finished");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, padding) == 60, "offsetof NRadEngine::CPhaseBlendUtil::padding");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, blendtime) == 64, "offsetof NRadEngine::CPhaseBlendUtil::blendtime");
static_assert(offsetof(::NRadEngine::CPhaseBlendUtil, curtime) == 72, "offsetof NRadEngine::CPhaseBlendUtil::curtime");

inline float NRadEngine::CPhaseBlendUtil::BlendProg() const { return blendprog; }
inline unsigned int NRadEngine::CPhaseBlendUtil::Finished() const { return finished; }
inline __int64 NRadEngine::CPhaseBlendUtil::UOverflow() const { return uoverflow; }
