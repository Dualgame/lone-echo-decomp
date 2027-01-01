#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsObjectiveCompleteExpression {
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
    CR14IsObjectiveCompleteExpression();
    void operator()(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression) == 24, "sizeof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression, componentname) == 8, "offsetof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression, objectiveid) == 16, "offsetof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::objectiveid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression, padding) == 20, "offsetof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::padding");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsObjectiveCompleteExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsObjectiveCompleteExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(objectiveid);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsObjectiveCompleteExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
