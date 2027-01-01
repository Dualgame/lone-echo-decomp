#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CReal3ToString {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector value_in;
    ::NRadEngine::SPad<4> pad;
    CReal3ToString();
    void operator()(::NRadEngine::CReal3ToString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CReal3ToString) == 16, "sizeof NRadEngine::CReal3ToString");
static_assert(offsetof(::NRadEngine::CReal3ToString, value_in) == 0, "offsetof NRadEngine::CReal3ToString::value_in");
static_assert(offsetof(::NRadEngine::CReal3ToString, pad) == 12, "offsetof NRadEngine::CReal3ToString::pad");
static_assert(sizeof(::NRadEngine::CReal3ToString::SOutput) == 64, "sizeof NRadEngine::CReal3ToString::SOutput");
static_assert(offsetof(::NRadEngine::CReal3ToString::SOutput, value_out) == 0, "offsetof NRadEngine::CReal3ToString::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CReal3ToString::CReal3ToString() {}
}
namespace NRadEngine {
template <class I> int CReal3ToString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CReal3ToString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
