#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLobbyStatusExpression {
public:
    struct SOutput {
    public:
        bool idle;
        bool menu;
        bool browser;
        bool finding;
        bool registering;
        bool creating;
        bool joinqueued;
        bool joinpending;
        bool joined;
        bool startingsession;
        bool ingame;
        bool completed;
        bool creationfailed;
        bool connectionfailed;
        bool joinerrorinternal;
        bool joinerrorinvalidlobby;
        bool joinerrortimeout;
        bool joinerrorlobbyfull;
        bool gamefailed;
        bool terminated;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetLobbyStatusExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput) == 24, "sizeof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, idle) == 0, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::idle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, menu) == 1, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::menu");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, browser) == 2, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::browser");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, finding) == 3, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::finding");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, registering) == 4, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::registering");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, creating) == 5, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::creating");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinqueued) == 6, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinqueued");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinpending) == 7, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinpending");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joined) == 8, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joined");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, startingsession) == 9, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::startingsession");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, ingame) == 10, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::ingame");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, completed) == 11, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::completed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, creationfailed) == 12, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::creationfailed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, connectionfailed) == 13, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::connectionfailed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinerrorinternal) == 14, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinerrorinternal");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinerrorinvalidlobby) == 15, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinerrorinvalidlobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinerrortimeout) == 16, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinerrortimeout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, joinerrorlobbyfull) == 17, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::joinerrorlobbyfull");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, gamefailed) == 18, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::gamefailed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, terminated) == 19, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::terminated");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14NetLobbyStatusExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLobbyStatusExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLobbyStatusExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(idle);
    RAD_INSPECT(menu);
    RAD_INSPECT(browser);
    RAD_INSPECT(finding);
    RAD_INSPECT(registering);
    RAD_INSPECT(creating);
    RAD_INSPECT(joinqueued);
    RAD_INSPECT(joinpending);
    RAD_INSPECT(joined);
    RAD_INSPECT(startingsession);
    RAD_INSPECT(ingame);
    RAD_INSPECT(completed);
    RAD_INSPECT(creationfailed);
    RAD_INSPECT(connectionfailed);
    RAD_INSPECT(joinerrorinternal);
    RAD_INSPECT(joinerrorinvalidlobby);
    RAD_INSPECT(joinerrortimeout);
    RAD_INSPECT(joinerrorlobbyfull);
    RAD_INSPECT(gamefailed);
    RAD_INSPECT(terminated);
    return 0;
}
}}
