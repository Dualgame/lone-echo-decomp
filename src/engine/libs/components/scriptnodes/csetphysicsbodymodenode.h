#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetPhysicsBodyModeNodeData; }
namespace NRadEngine {
struct SSetPhysicsBodyModeNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 physics;
    unsigned int mode;
    ::NRadEngine::SPad<4> pad_;
    SSetPhysicsBodyModeNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(physics);
        RAD_INSPECT(mode);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetPhysicsBodyModeNodeData) == 24, "sizeof NRadEngine::SSetPhysicsBodyModeNodeData");
static_assert(offsetof(::NRadEngine::SSetPhysicsBodyModeNodeData, actor) == 0, "offsetof NRadEngine::SSetPhysicsBodyModeNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetPhysicsBodyModeNodeData, physics) == 8, "offsetof NRadEngine::SSetPhysicsBodyModeNodeData::physics");
static_assert(offsetof(::NRadEngine::SSetPhysicsBodyModeNodeData, mode) == 16, "offsetof NRadEngine::SSetPhysicsBodyModeNodeData::mode");
static_assert(offsetof(::NRadEngine::SSetPhysicsBodyModeNodeData, pad_) == 20, "offsetof NRadEngine::SSetPhysicsBodyModeNodeData::pad_");
namespace NRadEngine {
class CSetPhysicsBodyModeNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetPhysicsBodyModeNode();
    void Enter(const ::NRadEngine::SSetPhysicsBodyModeNodeData &);
    void Exit(const ::NRadEngine::SSetPhysicsBodyModeNodeData &);
    unsigned int Update(const ::NRadEngine::SSetPhysicsBodyModeNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetPhysicsBodyModeNode) == 8, "sizeof NRadEngine::CSetPhysicsBodyModeNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
}

inline NRadEngine::SSetPhysicsBodyModeNodeData::SSetPhysicsBodyModeNodeData() { mode = 0; }
