#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PlayerCameraEnabledExpression {
public:
    struct SOutput {
    public:
        bool output = false;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression) == 16, "sizeof NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerCameraEnabledExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerCameraEnabledExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerCameraEnabledExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
