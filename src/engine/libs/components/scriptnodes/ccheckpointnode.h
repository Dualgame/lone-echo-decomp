#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SCheckpointNodeData; }
namespace NRadEngine {
struct SCheckpointNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 checkpoint;
    SCheckpointNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(checkpoint);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SCheckpointNodeData) == 16, "sizeof NRadEngine::SCheckpointNodeData");
static_assert(offsetof(::NRadEngine::SCheckpointNodeData, actor) == 0, "offsetof NRadEngine::SCheckpointNodeData::actor");
static_assert(offsetof(::NRadEngine::SCheckpointNodeData, checkpoint) == 8, "offsetof NRadEngine::SCheckpointNodeData::checkpoint");
namespace NRadEngine {
class CCheckpointNode : public ::NRadEngine::CComponentScriptNode {
public:
    CCheckpointNode();
    void Enter(const ::NRadEngine::SCheckpointNodeData &);
    void Exit(const ::NRadEngine::SCheckpointNodeData &);
    unsigned int Update(const ::NRadEngine::SCheckpointNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CCheckpointNode) == 8, "sizeof NRadEngine::CCheckpointNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SCheckpointNodeData::SCheckpointNodeData() { actor = ::NRadEngine::kEmptySymbol; checkpoint = ::NRadEngine::kEmptySymbol; }
}
