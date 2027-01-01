#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsPowerTargetGroupActiveExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    int group;
    ::NRadEngine::SPad<4> pad_;
    CR14IsPowerTargetGroupActiveExpression();
    void operator()(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression) == 24, "sizeof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression, group) == 16, "offsetof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::group");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPowerTargetGroupActiveExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(group);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPowerTargetGroupActiveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
