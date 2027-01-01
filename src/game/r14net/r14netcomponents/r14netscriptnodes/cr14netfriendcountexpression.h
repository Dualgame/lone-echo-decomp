#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetFriendCountExpression {
public:
    struct SOutput {
    public:
        unsigned int output = 0;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetFriendCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFriendCountExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetFriendCountExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFriendCountExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetFriendCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendCountExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetFriendCountExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFriendCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFriendCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
