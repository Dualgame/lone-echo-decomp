#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14LoadCheckpointNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LoadCheckpointNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 checkpoint;
    SR14LoadCheckpointNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(checkpoint);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LoadCheckpointNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14LoadCheckpointNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadCheckpointNodeData, level) == 0, "offsetof NRadEngine::NRadGame::SR14LoadCheckpointNodeData::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadCheckpointNodeData, checkpoint) == 8, "offsetof NRadEngine::NRadGame::SR14LoadCheckpointNodeData::checkpoint");
namespace NRadEngine { namespace NRadGame {
class CR14LoadCheckpointNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14LoadCheckpointNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LoadCheckpointNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LoadCheckpointNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LoadCheckpointNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LoadCheckpointNode) == 8, "sizeof NRadEngine::NRadGame::CR14LoadCheckpointNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14LoadCheckpointNodeData::SR14LoadCheckpointNodeData() : level(::NRadEngine::kEmptySymbol), checkpoint(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
