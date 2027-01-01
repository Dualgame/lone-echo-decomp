#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRealToString {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> value_out;
        template <class T0> int Inspect(T0 &);
    };
    float value_in;
    int precision;
    int minimumcharacters;
    CRealToString();
    void operator()(::NRadEngine::CRealToString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRealToString) == 12, "sizeof NRadEngine::CRealToString");
static_assert(offsetof(::NRadEngine::CRealToString, value_in) == 0, "offsetof NRadEngine::CRealToString::value_in");
static_assert(offsetof(::NRadEngine::CRealToString, precision) == 4, "offsetof NRadEngine::CRealToString::precision");
static_assert(offsetof(::NRadEngine::CRealToString, minimumcharacters) == 8, "offsetof NRadEngine::CRealToString::minimumcharacters");
static_assert(sizeof(::NRadEngine::CRealToString::SOutput) == 64, "sizeof NRadEngine::CRealToString::SOutput");
static_assert(offsetof(::NRadEngine::CRealToString::SOutput, value_out) == 0, "offsetof NRadEngine::CRealToString::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CRealToString::CRealToString() : value_in(0.0f), precision(-1), minimumcharacters(0) {}
}
namespace NRadEngine {
template <class I> int CRealToString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    RAD_INSPECT(precision);
    RAD_INSPECT(minimumcharacters);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRealToString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
