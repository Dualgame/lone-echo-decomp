#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIntToString {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> value_out;
        template <class T0> int Inspect(T0 &);
    };
    int value_in;
    int numleadingzeros;
    CIntToString();
    void operator()(::NRadEngine::CIntToString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIntToString) == 8, "sizeof NRadEngine::CIntToString");
static_assert(offsetof(::NRadEngine::CIntToString, value_in) == 0, "offsetof NRadEngine::CIntToString::value_in");
static_assert(offsetof(::NRadEngine::CIntToString, numleadingzeros) == 4, "offsetof NRadEngine::CIntToString::numleadingzeros");
static_assert(sizeof(::NRadEngine::CIntToString::SOutput) == 64, "sizeof NRadEngine::CIntToString::SOutput");
static_assert(offsetof(::NRadEngine::CIntToString::SOutput, value_out) == 0, "offsetof NRadEngine::CIntToString::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIntToString::CIntToString() : value_in(0), numleadingzeros(0) {}
}
namespace NRadEngine {
template <class I> int CIntToString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    RAD_INSPECT(numleadingzeros);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CIntToString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
