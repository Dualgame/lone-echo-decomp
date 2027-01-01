#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SocketLinkedObjectMaskExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression) == 16, "sizeof NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14SocketLinkedObjectMaskExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SocketLinkedObjectMaskExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SocketLinkedObjectMaskExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
