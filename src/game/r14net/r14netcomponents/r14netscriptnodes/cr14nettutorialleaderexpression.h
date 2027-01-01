#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTutorialLeaderExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned short teamid;
    void operator()(::NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTutorialLeaderExpression) == 2, "sizeof NRadEngine::NRadGame::CR14NetTutorialLeaderExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTutorialLeaderExpression, teamid) == 0, "offsetof NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::teamid");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetTutorialLeaderExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTutorialLeaderExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(teamid);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTutorialLeaderExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
