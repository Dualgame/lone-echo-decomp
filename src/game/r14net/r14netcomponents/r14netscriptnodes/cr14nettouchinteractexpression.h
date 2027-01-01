#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTouchInteractExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 ownerid;
        bool held = false;
        bool grabbedthisframe = false;
        bool releasedthisframe = false;
        bool canmove = true;
        float timesincelastheld = 0.0f;
        ::NRadEngine::C3Vector lastheldposition;
        unsigned short ownerteamid = 0xffff;
        unsigned short lastownerteamid = 0xffff;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput) == 32, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, ownerid) == 0, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, held) == 8, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::held");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, grabbedthisframe) == 9, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::grabbedthisframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, releasedthisframe) == 10, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::releasedthisframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, canmove) == 11, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::canmove");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, timesincelastheld) == 12, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::timesincelastheld");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, lastheldposition) == 16, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::lastheldposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, ownerteamid) == 28, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::ownerteamid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput, lastownerteamid) == 30, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractExpression::SOutput::lastownerteamid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTouchInteractExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(ownerid);
    RAD_INSPECT(ownerteamid);
    RAD_INSPECT(timesincelastheld);
    RAD_INSPECT(held);
    RAD_INSPECT(canmove);
    RAD_INSPECT(lastheldposition);
    RAD_INSPECT(lastownerteamid);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTouchInteractExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
