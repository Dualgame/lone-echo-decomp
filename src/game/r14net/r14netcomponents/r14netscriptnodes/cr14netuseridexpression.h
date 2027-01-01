#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUserIdExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 userid;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    CR14NetUserIdExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetUserIdExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserIdExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetUserIdExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserIdExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserIdExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserIdExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetUserIdExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserIdExpression::SOutput, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserIdExpression::SOutput::userid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserIdExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserIdExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    return 0;
}
}}
