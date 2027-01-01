#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TouchConnectedExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index;
    CR14TouchConnectedExpression();
    void operator()(::NRadEngine::NRadGame::CR14TouchConnectedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchConnectedExpression) == 4, "sizeof NRadEngine::NRadGame::CR14TouchConnectedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchConnectedExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14TouchConnectedExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchConnectedExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14TouchConnectedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchConnectedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TouchConnectedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14TouchConnectedExpression::CR14TouchConnectedExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchConnectedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchConnectedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
