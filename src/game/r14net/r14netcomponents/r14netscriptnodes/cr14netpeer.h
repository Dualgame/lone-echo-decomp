#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPeer {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 invalid;
        ::NRadEngine::CSymbol64 self;
        ::NRadEngine::CSymbol64 allpeers;
        ::NRadEngine::CSymbol64 selfandallpeers;
        ::NRadEngine::CSymbol64 server;
        ::NRadEngine::CSymbol64 sender;
        ::NRadEngine::CSymbol64 actor;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    CR14NetPeer();
    void operator()(::NRadEngine::NRadGame::CR14NetPeer::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPeer) == 8, "sizeof NRadEngine::NRadGame::CR14NetPeer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14NetPeer::actorname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPeer::SOutput) == 56, "sizeof NRadEngine::NRadGame::CR14NetPeer::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, invalid) == 0, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::invalid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, self) == 8, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::self");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, allpeers) == 16, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::allpeers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, selfandallpeers) == 24, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::selfandallpeers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, server) == 32, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::server");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, sender) == 40, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::sender");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPeer::SOutput, actor) == 48, "offsetof NRadEngine::NRadGame::CR14NetPeer::SOutput::actor");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPeer::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPeer::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(invalid);
    RAD_INSPECT(self);
    RAD_INSPECT(allpeers);
    RAD_INSPECT(selfandallpeers);
    RAD_INSPECT(server);
    RAD_INSPECT(sender);
    RAD_INSPECT(actor);
    return 0;
}
}}
