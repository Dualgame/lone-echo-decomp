#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetModelOffsetPositionNodeData; }
namespace NRadEngine {
struct SSetModelOffsetPositionNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    float x;
    float y;
    float z;
    ::NRadEngine::SPad<4> pad_;
    SSetModelOffsetPositionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(x);
        RAD_INSPECT(y);
        RAD_INSPECT(z);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetModelOffsetPositionNodeData) == 32, "sizeof NRadEngine::SSetModelOffsetPositionNodeData");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, actor) == 0, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, model) == 8, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::model");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, x) == 16, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::x");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, y) == 20, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::y");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, z) == 24, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::z");
static_assert(offsetof(::NRadEngine::SSetModelOffsetPositionNodeData, pad_) == 28, "offsetof NRadEngine::SSetModelOffsetPositionNodeData::pad_");
namespace NRadEngine {
class CSetModelOffsetPositionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetModelOffsetPositionNode();
    void Enter(const ::NRadEngine::SSetModelOffsetPositionNodeData &);
    void Exit(const ::NRadEngine::SSetModelOffsetPositionNodeData &);
    unsigned int Update(const ::NRadEngine::SSetModelOffsetPositionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetModelOffsetPositionNode) == 8, "sizeof NRadEngine::CSetModelOffsetPositionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetModelOffsetPositionNodeData::SSetModelOffsetPositionNodeData() { actor = ::NRadEngine::kEmptySymbol; model = ::NRadEngine::kEmptySymbol; z = 0.0f; y = 0.0f; x = 0.0f; }
}

inline NRadEngine::CSetModelOffsetPositionNode::CSetModelOffsetPositionNode() {}
