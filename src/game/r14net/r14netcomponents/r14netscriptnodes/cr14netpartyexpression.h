#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyExpression {
public:
    struct SOutput {
    public:
        bool ready = false;
        bool creating = false;
        bool joining = false;
        bool ishost = true;
        ::NRadEngine::SPad<2> pad;
        unsigned short team = 0xffff;
        unsigned int count = 0;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetPartyExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, ready) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::ready");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, creating) == 1, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::creating");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, joining) == 2, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::joining");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, ishost) == 3, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::ishost");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, pad) == 4, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, team) == 6, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::team");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyExpression::SOutput, count) == 8, "offsetof NRadEngine::NRadGame::CR14NetPartyExpression::SOutput::count");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
template <class I> int CR14NetPartyExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(ready);
    RAD_INSPECT(creating);
    RAD_INSPECT(joining);
    RAD_INSPECT(ishost);
    RAD_INSPECT(team);
    RAD_INSPECT(count);
    return 0;
}
}}
