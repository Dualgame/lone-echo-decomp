#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSecondsToTime {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> value_out;
        template <class T0> int Inspect(T0 &);
    };
    float value_in;
    bool showminutes;
    bool showseconds;
    bool showtenths;
    bool showhundredths;
    CSecondsToTime();
    void operator()(::NRadEngine::CSecondsToTime::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSecondsToTime) == 8, "sizeof NRadEngine::CSecondsToTime");
static_assert(offsetof(::NRadEngine::CSecondsToTime, value_in) == 0, "offsetof NRadEngine::CSecondsToTime::value_in");
static_assert(offsetof(::NRadEngine::CSecondsToTime, showminutes) == 4, "offsetof NRadEngine::CSecondsToTime::showminutes");
static_assert(offsetof(::NRadEngine::CSecondsToTime, showseconds) == 5, "offsetof NRadEngine::CSecondsToTime::showseconds");
static_assert(offsetof(::NRadEngine::CSecondsToTime, showtenths) == 6, "offsetof NRadEngine::CSecondsToTime::showtenths");
static_assert(offsetof(::NRadEngine::CSecondsToTime, showhundredths) == 7, "offsetof NRadEngine::CSecondsToTime::showhundredths");
static_assert(sizeof(::NRadEngine::CSecondsToTime::SOutput) == 64, "sizeof NRadEngine::CSecondsToTime::SOutput");
static_assert(offsetof(::NRadEngine::CSecondsToTime::SOutput, value_out) == 0, "offsetof NRadEngine::CSecondsToTime::SOutput::value_out");
namespace NRadEngine {
inline CSecondsToTime::CSecondsToTime() : value_in(0.0f) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSecondsToTime::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    RAD_INSPECT(showminutes);
    RAD_INSPECT(showseconds);
    RAD_INSPECT(showtenths);
    RAD_INSPECT(showhundredths);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSecondsToTime::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
