#pragma once

#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CRange; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CSignalTransform {
public:
    enum ERangeMode : int { eNormal = 0, eRepeat = 1, ePing = 2, ePingRepeat = 3 };
    ::NRadEngine::CSignalTransform::ERangeMode mode;
    int timebased;
    ::NRadEngine::CRange range;
    ::NRadEngine::CRange initial;
    float cps;
    float cyclelimit;
    float input;
    float result;
    CSignalTransform();
    CSignalTransform(int, ::NRadEngine::CRange, ::NRadEngine::CRange, float, int);
    void Reset();
    void Update(const float) const;
    float Value() const;
    unsigned int TimeBased() const;
    void SetMode(::NRadEngine::CSignalTransform::ERangeMode);
    void SetCyclesPerSec(float);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CSignalTransform) == 40, "sizeof NRadEngine::CSignalTransform");
static_assert(offsetof(::NRadEngine::CSignalTransform, mode) == 0, "offsetof NRadEngine::CSignalTransform::mode");
static_assert(offsetof(::NRadEngine::CSignalTransform, timebased) == 4, "offsetof NRadEngine::CSignalTransform::timebased");
static_assert(offsetof(::NRadEngine::CSignalTransform, range) == 8, "offsetof NRadEngine::CSignalTransform::range");
static_assert(offsetof(::NRadEngine::CSignalTransform, initial) == 16, "offsetof NRadEngine::CSignalTransform::initial");
static_assert(offsetof(::NRadEngine::CSignalTransform, cps) == 24, "offsetof NRadEngine::CSignalTransform::cps");
static_assert(offsetof(::NRadEngine::CSignalTransform, cyclelimit) == 28, "offsetof NRadEngine::CSignalTransform::cyclelimit");
static_assert(offsetof(::NRadEngine::CSignalTransform, input) == 32, "offsetof NRadEngine::CSignalTransform::input");
static_assert(offsetof(::NRadEngine::CSignalTransform, result) == 36, "offsetof NRadEngine::CSignalTransform::result");
inline float NRadEngine::CSignalTransform::Value() const { return result; }

inline void NRadEngine::CSignalTransform::SetMode(::NRadEngine::CSignalTransform::ERangeMode a0) { mode = a0; }
inline unsigned int NRadEngine::CSignalTransform::TimeBased() const { return timebased; }
