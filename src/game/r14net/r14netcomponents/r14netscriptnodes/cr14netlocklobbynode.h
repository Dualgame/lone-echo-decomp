#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetLockLobbyNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetLockLobbyNodeData {
public:
    unsigned int lock;
    ::NRadEngine::SPad<4> pad_;
    SR14NetLockLobbyNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLockLobbyNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14NetLockLobbyNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLockLobbyNodeData, lock) == 0, "offsetof NRadEngine::NRadGame::SR14NetLockLobbyNodeData::lock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLockLobbyNodeData, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14NetLockLobbyNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14NetLockLobbyNode : public ::NRadEngine::CComponentScriptNode {
public:
    unsigned int equipped;
    ::NRadEngine::SPad<4> pad_;
    CR14NetLockLobbyNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetLockLobbyNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetLockLobbyNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetLockLobbyNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLockLobbyNode) == 16, "sizeof NRadEngine::NRadGame::CR14NetLockLobbyNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLockLobbyNode, equipped) == 8, "offsetof NRadEngine::NRadGame::CR14NetLockLobbyNode::equipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLockLobbyNode, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14NetLockLobbyNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetLockLobbyNodeData::SR14NetLockLobbyNodeData() : lock(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetLockLobbyNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(lock);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetLockLobbyNode::CR14NetLockLobbyNode() : equipped(0) {}
