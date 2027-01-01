#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLevelIconExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 icon;
        template <class T0> int Inspect(T0 &);
    };
    int level;
    ::NRadEngine::SPad<4> pad_;
    CR14NetLevelIconExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLevelIconExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLevelIconExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetLevelIconExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLevelIconExpression, level) == 0, "offsetof NRadEngine::NRadGame::CR14NetLevelIconExpression::level");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLevelIconExpression, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetLevelIconExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLevelIconExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetLevelIconExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLevelIconExpression::SOutput, icon) == 0, "offsetof NRadEngine::NRadGame::CR14NetLevelIconExpression::SOutput::icon");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLevelIconExpression::CR14NetLevelIconExpression() : level(-1) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLevelIconExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(level);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLevelIconExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(icon);
    return 0;
}
}}
