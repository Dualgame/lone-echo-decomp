#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetReturnToLobbyNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetReturnToLobbyNodeData {
public:
    SR14NetReturnToLobbyNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetReturnToLobbyNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetReturnToLobbyNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetReturnToLobbyNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetReturnToLobbyNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetReturnToLobbyNodeData::SR14NetReturnToLobbyNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetReturnToLobbyNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetReturnToLobbyNode::CR14NetReturnToLobbyNode() {}
