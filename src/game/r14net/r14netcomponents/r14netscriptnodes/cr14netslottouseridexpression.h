#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetSlotToUserIdExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 userid;
        ::NRadEngine::CSymbol64 actor;
        template <class T0> int Inspect(T0 &);
    };
    unsigned short slot;
    CR14NetSlotToUserIdExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression) == 2, "sizeof NRadEngine::NRadGame::CR14NetSlotToUserIdExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression, slot) == 0, "offsetof NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::slot");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput::userid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput, actor) == 8, "offsetof NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::SOutput::actor");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSlotToUserIdExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(slot);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSlotToUserIdExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    RAD_INSPECT(actor);
    return 0;
}
}}
