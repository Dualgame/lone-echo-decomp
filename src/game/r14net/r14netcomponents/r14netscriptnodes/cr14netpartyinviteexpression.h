#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyInviteExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> sender;
        ::NRadEngine::CSymbol64 senttime = ::NRadEngine::CSymbol64((unsigned __int64)0);
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index = 0xffffffff;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInviteExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetPartyInviteExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInviteExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyInviteExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput) == 72, "sizeof NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput, sender) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput::sender");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput, senttime) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyInviteExpression::SOutput::senttime");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInviteExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInviteExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(sender);
    RAD_INSPECT(senttime);
    return 0;
}
}}
