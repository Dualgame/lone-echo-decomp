#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DistanceFromNearestHandToJointExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 jointname;
    void operator()(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression) == 24, "sizeof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression, jointname) == 16, "offsetof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::jointname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DistanceFromNearestHandToJointExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DistanceFromNearestHandToJointExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(jointname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DistanceFromNearestHandToJointExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
