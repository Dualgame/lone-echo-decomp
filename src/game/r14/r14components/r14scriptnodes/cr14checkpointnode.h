#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CheckpointNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CheckpointNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 spawnpoint;
    SR14CheckpointNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(spawnpoint);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CheckpointNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14CheckpointNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CheckpointNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14CheckpointNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CheckpointNodeData, spawnpoint) == 8, "offsetof NRadEngine::NRadGame::SR14CheckpointNodeData::spawnpoint");
namespace NRadEngine { namespace NRadGame {
class CR14CheckpointNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CheckpointNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CheckpointNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CheckpointNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14CheckpointNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CheckpointNode) == 8, "sizeof NRadEngine::NRadGame::CR14CheckpointNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CheckpointNodeData::SR14CheckpointNodeData() { actor = ::NRadEngine::kEmptySymbol; spawnpoint = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
