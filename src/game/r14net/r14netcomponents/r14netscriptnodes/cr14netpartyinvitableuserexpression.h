#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyInvitableUserExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 id;
        ::NRadEngine::CFixedStringT<64> name;
        ::NRadEngine::CFixedStringT<64> status;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index = 0xffffffff;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput) == 136, "sizeof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput, id) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput::id");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput, name) == 8, "offsetof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput, status) == 72, "offsetof NRadEngine::NRadGame::CR14NetPartyInvitableUserExpression::SOutput::status");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInvitableUserExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyInvitableUserExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(id);
    RAD_INSPECT(name);
    RAD_INSPECT(status);
    return 0;
}
}}
