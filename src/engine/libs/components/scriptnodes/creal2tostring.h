#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CReal2ToString {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C2Vector value_in;
    ::NRadEngine::SPad<4> pad;
    CReal2ToString();
    void operator()(::NRadEngine::CReal2ToString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CReal2ToString) == 12, "sizeof NRadEngine::CReal2ToString");
static_assert(offsetof(::NRadEngine::CReal2ToString, value_in) == 0, "offsetof NRadEngine::CReal2ToString::value_in");
static_assert(offsetof(::NRadEngine::CReal2ToString, pad) == 8, "offsetof NRadEngine::CReal2ToString::pad");
static_assert(sizeof(::NRadEngine::CReal2ToString::SOutput) == 64, "sizeof NRadEngine::CReal2ToString::SOutput");
static_assert(offsetof(::NRadEngine::CReal2ToString::SOutput, value_out) == 0, "offsetof NRadEngine::CReal2ToString::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CReal2ToString::CReal2ToString() {}
}
namespace NRadEngine {
template <class I> int CReal2ToString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CReal2ToString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
