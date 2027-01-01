#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SDetachFromJointNodeData; }
namespace NRadEngine {
struct SDetachFromJointNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 modelactor;
    ::NRadEngine::CSymbol64 modelcomponent;
    SDetachFromJointNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(modelactor);
        RAD_INSPECT(modelcomponent);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDetachFromJointNodeData) == 32, "sizeof NRadEngine::SDetachFromJointNodeData");
static_assert(offsetof(::NRadEngine::SDetachFromJointNodeData, actor) == 0, "offsetof NRadEngine::SDetachFromJointNodeData::actor");
static_assert(offsetof(::NRadEngine::SDetachFromJointNodeData, component) == 8, "offsetof NRadEngine::SDetachFromJointNodeData::component");
static_assert(offsetof(::NRadEngine::SDetachFromJointNodeData, modelactor) == 16, "offsetof NRadEngine::SDetachFromJointNodeData::modelactor");
static_assert(offsetof(::NRadEngine::SDetachFromJointNodeData, modelcomponent) == 24, "offsetof NRadEngine::SDetachFromJointNodeData::modelcomponent");
namespace NRadEngine {
class CDetachFromJointNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDetachFromJointNode();
    void Enter(const ::NRadEngine::SDetachFromJointNodeData &);
    void Exit(const ::NRadEngine::SDetachFromJointNodeData &);
    unsigned int Update(const ::NRadEngine::SDetachFromJointNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDetachFromJointNode) == 8, "sizeof NRadEngine::CDetachFromJointNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDetachFromJointNodeData::SDetachFromJointNodeData() {}
}
