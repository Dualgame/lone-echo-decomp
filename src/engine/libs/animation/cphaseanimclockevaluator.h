#pragma once

#include "engine/libs/animation/canimclockevaluator.h"
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine {
class CPhaseAnimClockEvaluator : public ::NRadEngine::CAnimClockEvaluator {
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)23; }
    CPhaseAnimClockEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual float GetProgress();
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    unsigned int InPhaseMode() const;
    void SetInPhaseMode(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhaseAnimClockEvaluator) == 112, "sizeof NRadEngine::CPhaseAnimClockEvaluator");

namespace NRadEngine {
inline CPhaseAnimClockEvaluator::CPhaseAnimClockEvaluator(const CEvaluatorInit &init) : CAnimClockEvaluator(init) { flags.Set(0x200); }
}

namespace NRadEngine {
inline unsigned int CPhaseAnimClockEvaluator::InPhaseMode() const { return flags.True(0x200); }
inline void CPhaseAnimClockEvaluator::SetInPhaseMode(unsigned int inphasemode) { flags.SetTo(0x200, inphasemode); }
}

namespace NRadEngine {
}
