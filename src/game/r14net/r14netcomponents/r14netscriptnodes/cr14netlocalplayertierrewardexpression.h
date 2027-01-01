#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLocalPlayerTierRewardExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> stat;
        ::NRadEngine::CFixedStringT<64> tier;
        int xp;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput) == 132, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput, stat) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput::stat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput, tier) == 64, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput::tier");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput, xp) == 128, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerTierRewardExpression::SOutput::xp");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerTierRewardExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerTierRewardExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(stat);
    RAD_INSPECT(tier);
    RAD_INSPECT(xp);
    return 0;
}
}}
