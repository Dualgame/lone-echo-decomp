#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTopAwardsCountExpression {
public:
    struct SOutput {
    public:
        int count;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTopAwardsCountExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetTopAwardsCountExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput, count) == 0, "offsetof NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput::count");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetTopAwardsCountExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTopAwardsCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTopAwardsCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(count);
    return 0;
}
}}
