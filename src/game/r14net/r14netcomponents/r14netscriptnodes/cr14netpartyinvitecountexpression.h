#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyInviteCountExpression {
public:
    struct SOutput {
    public:
        unsigned int output = 0;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetPartyInviteCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInviteCountExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetPartyInviteCountExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInviteCountExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetPartyInviteCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInviteCountExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyInviteCountExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInviteCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInviteCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
