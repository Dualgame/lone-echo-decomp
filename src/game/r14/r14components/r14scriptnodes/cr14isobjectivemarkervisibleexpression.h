#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsObjectiveMarkerVisibleExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int objectiveid;
    ::NRadEngine::SPad<4> padding;
    CR14IsObjectiveMarkerVisibleExpression();
    void operator()(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression) == 24, "sizeof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression, componentname) == 8, "offsetof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression, objectiveid) == 16, "offsetof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::objectiveid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression, padding) == 20, "offsetof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::padding");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsObjectiveMarkerVisibleExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(objectiveid);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsObjectiveMarkerVisibleExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
