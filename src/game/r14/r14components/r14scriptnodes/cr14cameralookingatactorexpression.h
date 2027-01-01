#pragma once

#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14CameraLookingAtActorExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    bool useraycast;
    ::NRadEngine::SPad<3> pad;
    float angle;
    CR14CameraLookingAtActorExpression();
    void operator()(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression) == 16, "sizeof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression, useraycast) == 8, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::useraycast");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression, pad) == 9, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression, angle) == 12, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::angle");
static_assert(sizeof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtActorExpression::SOutput::output");
namespace NRadEngine { namespace NRadGame {
inline CR14CameraLookingAtActorExpression::CR14CameraLookingAtActorExpression() { actor = ::NRadEngine::kEmptySymbol; useraycast = false; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CameraLookingAtActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(useraycast);
    RAD_INSPECT(angle);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CameraLookingAtActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
