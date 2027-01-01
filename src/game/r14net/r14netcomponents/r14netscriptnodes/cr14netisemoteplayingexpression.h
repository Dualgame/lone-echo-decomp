#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetIsEmotePlayingExpression {
public:
    struct SOutput {
    public:
        bool playing;
        template <class T0> int Inspect(T0 &);
    };
    CR14NetIsEmotePlayingExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression::SOutput, playing) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsEmotePlayingExpression::SOutput::playing");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetIsEmotePlayingExpression::CR14NetIsEmotePlayingExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsEmotePlayingExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsEmotePlayingExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(playing);
    return 0;
}
}}
