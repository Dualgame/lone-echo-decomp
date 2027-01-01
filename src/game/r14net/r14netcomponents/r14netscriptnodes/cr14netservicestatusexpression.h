#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetServiceStatusExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> status;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetServiceStatusExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServiceStatusExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetServiceStatusExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServiceStatusExpression::SOutput) == 64, "sizeof NRadEngine::NRadGame::CR14NetServiceStatusExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServiceStatusExpression::SOutput, status) == 0, "offsetof NRadEngine::NRadGame::CR14NetServiceStatusExpression::SOutput::status");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServiceStatusExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServiceStatusExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(status);
    return 0;
}
}}
