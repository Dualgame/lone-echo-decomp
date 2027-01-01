#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSendEventNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSendEventNodeData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 peer;
    ::NRadEngine::CSymbol64 excludepeer;
    unsigned short teamid = 0xffff;
    ::NRadEngine::SPad<2> pad;
    unsigned int relay = 0;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(peer);
        RAD_INSPECT(excludepeer);
        RAD_INSPECT(teamid);
        RAD_INSPECT(relay);
        return 0;
    }
    SR14NetSendEventNodeData();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSendEventNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14NetSendEventNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, peer) == 8, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::peer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, excludepeer) == 16, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::excludepeer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, teamid) == 24, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, pad) == 26, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSendEventNodeData, relay) == 28, "offsetof NRadEngine::NRadGame::SR14NetSendEventNodeData::relay");
namespace NRadEngine { namespace NRadGame {
class CR14NetSendEventNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSendEventNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSendEventNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSendEventNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSendEventNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSendEventNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetSendEventNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
inline NRadEngine::NRadGame::SR14NetSendEventNodeData::SR14NetSendEventNodeData()
    : peer((unsigned __int64)::NRadEngine::SPeer::kInvalidPeer), excludepeer((unsigned __int64)::NRadEngine::SPeer::kInvalidPeer) {}
