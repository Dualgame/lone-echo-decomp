#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ThrownObjectIsLeftExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 jointname;
    ::NRadEngine::CSymbol64 thrownactor;
    ::NRadEngine::CSymbol64 thrownactorgs;
    ::NRadEngine::CSymbol64 throwncomponent;
    float angle;
    ::NRadEngine::SPad<4> pad_;
    CR14ThrownObjectIsLeftExpression();
    void operator()(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression) == 56, "sizeof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, jointname) == 16, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::jointname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, thrownactor) == 24, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::thrownactor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, thrownactorgs) == 32, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::thrownactorgs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, throwncomponent) == 40, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::throwncomponent");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, angle) == 48, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::angle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression, pad_) == 52, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ThrownObjectIsLeftExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14ThrownObjectIsLeftExpression::CR14ThrownObjectIsLeftExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), thrownactor(::NRadEngine::kEmptySymbol), thrownactorgs(::NRadEngine::kEmptySymbol), throwncomponent(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ThrownObjectIsLeftExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(jointname);
    RAD_INSPECT(thrownactor);
    RAD_INSPECT(thrownactorgs);
    RAD_INSPECT(throwncomponent);
    RAD_INSPECT(angle);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ThrownObjectIsLeftExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
