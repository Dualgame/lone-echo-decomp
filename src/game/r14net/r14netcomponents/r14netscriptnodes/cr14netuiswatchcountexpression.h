#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUISwatchCountExpression {
public:
    struct SOutput {
    public:
        int count;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 category;
    void operator()(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetUISwatchCountExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression, category) == 0, "offsetof NRadEngine::NRadGame::CR14NetUISwatchCountExpression::category");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput, count) == 0, "offsetof NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput::count");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetUISwatchCountExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUISwatchCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(category);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUISwatchCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(count);
    return 0;
}
}}
