#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetPhysicsPriorityNodeData; }
namespace NRadEngine {
struct SSetPhysicsPriorityNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    float priority = 0.0f;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(priority);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetPhysicsPriorityNodeData) == 24, "sizeof NRadEngine::SSetPhysicsPriorityNodeData");
static_assert(offsetof(::NRadEngine::SSetPhysicsPriorityNodeData, actor) == 0, "offsetof NRadEngine::SSetPhysicsPriorityNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetPhysicsPriorityNodeData, component) == 8, "offsetof NRadEngine::SSetPhysicsPriorityNodeData::component");
static_assert(offsetof(::NRadEngine::SSetPhysicsPriorityNodeData, priority) == 16, "offsetof NRadEngine::SSetPhysicsPriorityNodeData::priority");
static_assert(offsetof(::NRadEngine::SSetPhysicsPriorityNodeData, pad) == 20, "offsetof NRadEngine::SSetPhysicsPriorityNodeData::pad");
namespace NRadEngine {
class CSetPhysicsPriorityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetPhysicsPriorityNode();
    void Enter(const ::NRadEngine::SSetPhysicsPriorityNodeData &);
    void Exit(const ::NRadEngine::SSetPhysicsPriorityNodeData &);
    unsigned int Update(const ::NRadEngine::SSetPhysicsPriorityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetPhysicsPriorityNode) == 8, "sizeof NRadEngine::CSetPhysicsPriorityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
