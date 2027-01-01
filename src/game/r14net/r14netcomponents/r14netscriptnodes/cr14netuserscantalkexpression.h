#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUsersCanTalkExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 sender;
    ::NRadEngine::CSymbol64 receiver;
    CR14NetUsersCanTalkExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetUsersCanTalkExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression, sender) == 0, "offsetof NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::sender");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression, receiver) == 8, "offsetof NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::receiver");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUsersCanTalkExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(sender);
    RAD_INSPECT(receiver);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUsersCanTalkExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
