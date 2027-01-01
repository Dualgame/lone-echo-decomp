#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLocalPlayerPingExpression {
public:
    struct SOutput {
    public:
        int ping;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    CR14NetLocalPlayerPingExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput, ping) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput::ping");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerPingExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLocalPlayerPingExpression::CR14NetLocalPlayerPingExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerPingExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerPingExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(ping);
    return 0;
}
}}
