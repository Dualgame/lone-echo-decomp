#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PlayerDeathExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 husknodeid;
        int reason;
        int limb;
        ::NRadEngine::C3Vector headpos;
        ::NRadEngine::C3Vector lhandpos;
        ::NRadEngine::C3Vector rhandpos;
        float creepradius;
        ::NRadEngine::C3Vector headrot;
        ::NRadEngine::C3Vector lhandrot;
        ::NRadEngine::C3Vector rhandrot;
        ::NRadEngine::C3Vector creeppos;
        ::NRadEngine::C3Vector creepnorm;
        ::NRadEngine::C3Vector velocity;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerDeathExpression) == 16, "sizeof NRadEngine::NRadGame::CR14PlayerDeathExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput) == 128, "sizeof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, husknodeid) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::husknodeid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, reason) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::reason");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, limb) == 12, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::limb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, headpos) == 16, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::headpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, lhandpos) == 28, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::lhandpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, rhandpos) == 40, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::rhandpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, creepradius) == 52, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::creepradius");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, headrot) == 56, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::headrot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, lhandrot) == 68, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::lhandrot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, rhandrot) == 80, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::rhandrot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, creeppos) == 92, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::creeppos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, creepnorm) == 104, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::creepnorm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput, velocity) == 116, "offsetof NRadEngine::NRadGame::CR14PlayerDeathExpression::SOutput::velocity");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerDeathExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(husknodeid);
    RAD_INSPECT(reason);
    RAD_INSPECT(limb);
    RAD_INSPECT(headpos);
    RAD_INSPECT(lhandpos);
    RAD_INSPECT(rhandpos);
    RAD_INSPECT(creepradius);
    RAD_INSPECT(headrot);
    RAD_INSPECT(lhandrot);
    RAD_INSPECT(rhandrot);
    RAD_INSPECT(creeppos);
    RAD_INSPECT(creepnorm);
    RAD_INSPECT(velocity);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerDeathExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
