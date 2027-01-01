#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipAllMutedExpression {
public:
    struct SOutput {
    public:
        bool allmuted;
        ::NRadEngine::SPad<4> pad;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 userid;
    void operator()(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetVoipAllMutedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::userid");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput) == 5, "sizeof NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput, allmuted) == 0, "offsetof NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput::allmuted");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput, pad) == 1, "offsetof NRadEngine::NRadGame::CR14NetVoipAllMutedExpression::SOutput::pad");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetVoipAllMutedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetVoipAllMutedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(allmuted);
    return 0;
}
}}
