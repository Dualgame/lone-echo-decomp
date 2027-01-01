#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FlagBaseExpression {
public:
    struct SOutput {
    public:
        unsigned short lastscoreteam;
        unsigned short lastscorepoints;
        unsigned short scorezoneindex;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::C3Vector flagposition;
    ::NRadEngine::SPad<4> pad;
    void operator()(::NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseExpression) == 24, "sizeof NRadEngine::NRadGame::CR14FlagBaseExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression, flagposition) == 8, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::flagposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression, pad) == 20, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput) == 6, "sizeof NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput, lastscoreteam) == 0, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput::lastscoreteam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput, lastscorepoints) == 2, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput::lastscorepoints");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput, scorezoneindex) == 4, "offsetof NRadEngine::NRadGame::CR14FlagBaseExpression::SOutput::scorezoneindex");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FlagBaseExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(flagposition);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FlagBaseExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(lastscoreteam);
    RAD_INSPECT(lastscorepoints);
    RAD_INSPECT(scorezoneindex);
    return 0;
}
}}
