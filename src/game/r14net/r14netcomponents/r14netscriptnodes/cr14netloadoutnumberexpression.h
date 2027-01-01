#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLoadoutNumberExpression {
public:
    struct SOutput {
    public:
        unsigned short number;
        template <class T0> int Inspect(T0 &);
    };
    CR14NetLoadoutNumberExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLoadoutNumberExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLoadoutNumberExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetLoadoutNumberExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLoadoutNumberExpression::SOutput) == 2, "sizeof NRadEngine::NRadGame::CR14NetLoadoutNumberExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLoadoutNumberExpression::SOutput, number) == 0, "offsetof NRadEngine::NRadGame::CR14NetLoadoutNumberExpression::SOutput::number");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLoadoutNumberExpression::CR14NetLoadoutNumberExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLoadoutNumberExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLoadoutNumberExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(number);
    return 0;
}
}}
