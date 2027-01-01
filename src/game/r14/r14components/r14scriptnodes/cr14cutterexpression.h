#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14CutterExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector hitposws;
        float convergence;
        float beamrange;
        bool leftequipped;
        bool rightequipped;
        bool buttonheld;
        bool beamactive;
        bool aimingatcuttable;
        ::NRadEngine::SPad<3> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14CutterExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterExpression) == 16, "sizeof NRadEngine::NRadGame::CR14CutterExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14CutterExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14CutterExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput) == 28, "sizeof NRadEngine::NRadGame::CR14CutterExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, hitposws) == 0, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::hitposws");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, convergence) == 12, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::convergence");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, beamrange) == 16, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::beamrange");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, leftequipped) == 20, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::leftequipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, rightequipped) == 21, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::rightequipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, buttonheld) == 22, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::buttonheld");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, beamactive) == 23, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::beamactive");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, aimingatcuttable) == 24, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::aimingatcuttable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterExpression::SOutput, pad_) == 25, "offsetof NRadEngine::NRadGame::CR14CutterExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CutterExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(hitposws);
    RAD_INSPECT(convergence);
    RAD_INSPECT(beamrange);
    RAD_INSPECT(leftequipped);
    RAD_INSPECT(rightequipped);
    RAD_INSPECT(buttonheld);
    RAD_INSPECT(beamactive);
    RAD_INSPECT(aimingatcuttable);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CutterExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
