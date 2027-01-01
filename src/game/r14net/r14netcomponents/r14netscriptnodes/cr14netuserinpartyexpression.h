#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUserInPartyExpression {
public:
    struct SOutput {
    public:
        bool output = false;
        template <class T0> int Inspect(T0 &);
    };
    unsigned short userslot = 0xffff;
    void operator()(::NRadEngine::NRadGame::CR14NetUserInPartyExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserInPartyExpression) == 2, "sizeof NRadEngine::NRadGame::CR14NetUserInPartyExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserInPartyExpression, userslot) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserInPartyExpression::userslot");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserInPartyExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetUserInPartyExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserInPartyExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserInPartyExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserInPartyExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userslot);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserInPartyExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
