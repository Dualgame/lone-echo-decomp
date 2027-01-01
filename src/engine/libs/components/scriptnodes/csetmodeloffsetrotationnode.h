#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetModelOffsetRotationNodeData; }
namespace NRadEngine {
struct SSetModelOffsetRotationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    float yaw;
    float pitch;
    float roll;
    ::NRadEngine::SPad<4> pad_;
    SSetModelOffsetRotationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(yaw);
        RAD_INSPECT(pitch);
        RAD_INSPECT(roll);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetModelOffsetRotationNodeData) == 32, "sizeof NRadEngine::SSetModelOffsetRotationNodeData");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, actor) == 0, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, model) == 8, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::model");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, yaw) == 16, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::yaw");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, pitch) == 20, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::pitch");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, roll) == 24, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::roll");
static_assert(offsetof(::NRadEngine::SSetModelOffsetRotationNodeData, pad_) == 28, "offsetof NRadEngine::SSetModelOffsetRotationNodeData::pad_");
namespace NRadEngine {
class CSetModelOffsetRotationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetModelOffsetRotationNode();
    void Enter(const ::NRadEngine::SSetModelOffsetRotationNodeData &);
    void Exit(const ::NRadEngine::SSetModelOffsetRotationNodeData &);
    unsigned int Update(const ::NRadEngine::SSetModelOffsetRotationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetModelOffsetRotationNode) == 8, "sizeof NRadEngine::CSetModelOffsetRotationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetModelOffsetRotationNodeData::SSetModelOffsetRotationNodeData() { actor = ::NRadEngine::kEmptySymbol; model = ::NRadEngine::kEmptySymbol; roll = 0.0f; pitch = 0.0f; yaw = 0.0f; }
}

inline NRadEngine::CSetModelOffsetRotationNode::CSetModelOffsetRotationNode() {}
