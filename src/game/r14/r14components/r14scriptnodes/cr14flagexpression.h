#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FlagExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector pointzonebarrierintersectionpoint;
        ::NRadEngine::C3Vector pointzonebarrierintersectionrotation;
        unsigned __int64 pointzonebarrierintersectionteamid;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    void operator()(::NRadEngine::NRadGame::CR14FlagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagExpression) == 8, "sizeof NRadEngine::NRadGame::CR14FlagExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14FlagExpression::actorname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagExpression::SOutput) == 32, "sizeof NRadEngine::NRadGame::CR14FlagExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagExpression::SOutput, pointzonebarrierintersectionpoint) == 0, "offsetof NRadEngine::NRadGame::CR14FlagExpression::SOutput::pointzonebarrierintersectionpoint");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagExpression::SOutput, pointzonebarrierintersectionrotation) == 12, "offsetof NRadEngine::NRadGame::CR14FlagExpression::SOutput::pointzonebarrierintersectionrotation");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagExpression::SOutput, pointzonebarrierintersectionteamid) == 24, "offsetof NRadEngine::NRadGame::CR14FlagExpression::SOutput::pointzonebarrierintersectionteamid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FlagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FlagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(pointzonebarrierintersectionpoint);
    RAD_INSPECT(pointzonebarrierintersectionrotation);
    RAD_INSPECT(pointzonebarrierintersectionteamid);
    return 0;
}
}}
