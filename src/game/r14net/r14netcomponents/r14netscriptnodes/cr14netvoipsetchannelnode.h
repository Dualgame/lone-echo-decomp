#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetVoipSetChannelNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipSetChannelNodeData {
public:
    unsigned char mode = 0;
    unsigned char blueteam = 0;
    unsigned char redteam = 0;
    unsigned char captains = 0;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(mode);
        RAD_INSPECT(blueteam);
        RAD_INSPECT(redteam);
        RAD_INSPECT(captains);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData, mode) == 0, "offsetof NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData::mode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData, blueteam) == 1, "offsetof NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData::blueteam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData, redteam) == 2, "offsetof NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData::redteam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData, captains) == 3, "offsetof NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData::captains");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipSetChannelNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetVoipSetChannelNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipSetChannelNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetVoipSetChannelNode");

#include "engine/libs/essentials/inspectutils.h"
namespace NRadEngine { namespace NRadGame {
}}
