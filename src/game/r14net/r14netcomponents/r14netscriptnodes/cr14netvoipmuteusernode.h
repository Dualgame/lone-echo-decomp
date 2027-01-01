#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetVoipMuteUserNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipMuteUserNodeData {
public:
    ::NRadEngine::CSymbol64 userid;
    unsigned char mute = 0;
    unsigned char muteall = 0;
    unsigned char unmuteall = 0;
    ::NRadEngine::SPad<5> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(userid);
        RAD_INSPECT(mute);
        RAD_INSPECT(muteall);
        RAD_INSPECT(unmuteall);
        RAD_INSPECT(pad);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData, mute) == 8, "offsetof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData::mute");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData, muteall) == 9, "offsetof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData::muteall");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData, unmuteall) == 10, "offsetof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData::unmuteall");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData, pad) == 11, "offsetof NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipMuteUserNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetVoipMuteUserNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipMuteUserNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetVoipMuteUserNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
