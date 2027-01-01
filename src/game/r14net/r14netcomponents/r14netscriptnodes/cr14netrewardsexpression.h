#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetRewardsExpression {
public:
    struct SOutput {
    public:
        int matchcomplete;
        int mvp;
        int win;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRewardsExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetRewardsExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput, matchcomplete) == 0, "offsetof NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput::matchcomplete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput, mvp) == 4, "offsetof NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput::mvp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput, win) == 8, "offsetof NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput::win");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14NetRewardsExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetRewardsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetRewardsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(matchcomplete);
    RAD_INSPECT(mvp);
    RAD_INSPECT(win);
    return 0;
}
}}
