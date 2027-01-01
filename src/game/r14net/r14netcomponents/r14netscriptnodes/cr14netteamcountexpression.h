#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTeamCountExpression {
public:
    struct SOutput {
    public:
        unsigned short teamcount;
        template <class T0> int Inspect(T0 &);
    };
    unsigned short teamidx;
    CR14NetTeamCountExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetTeamCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamCountExpression) == 2, "sizeof NRadEngine::NRadGame::CR14NetTeamCountExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamCountExpression, teamidx) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamCountExpression::teamidx");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamCountExpression::SOutput) == 2, "sizeof NRadEngine::NRadGame::CR14NetTeamCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamCountExpression::SOutput, teamcount) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamCountExpression::SOutput::teamcount");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTeamCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(teamidx);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTeamCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(teamcount);
    return 0;
}
}}
