#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HeldObjectHasTagExpression {
public:
    struct SOutput {
    public:
        bool hastag;
        ::NRadEngine::SPad<7> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 tagname;
    void operator()(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression) == 16, "sizeof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression, tagname) == 8, "offsetof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::tagname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput, hastag) == 0, "offsetof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput::hastag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14HeldObjectHasTagExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeldObjectHasTagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(tagname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeldObjectHasTagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(hastag);
    return 0;
}
}}
