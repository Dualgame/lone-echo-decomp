#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSendEventGlobalNodeData; }
namespace NRadEngine {
struct SSendEventGlobalNodeData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    SSendEventGlobalNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSendEventGlobalNodeData) == 24, "sizeof NRadEngine::SSendEventGlobalNodeData");
static_assert(offsetof(::NRadEngine::SSendEventGlobalNodeData, name) == 0, "offsetof NRadEngine::SSendEventGlobalNodeData::name");
static_assert(offsetof(::NRadEngine::SSendEventGlobalNodeData, actor) == 8, "offsetof NRadEngine::SSendEventGlobalNodeData::actor");
static_assert(offsetof(::NRadEngine::SSendEventGlobalNodeData, component) == 16, "offsetof NRadEngine::SSendEventGlobalNodeData::component");
namespace NRadEngine {
class CSendEventGlobalNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSendEventGlobalNode();
    void Enter(const ::NRadEngine::SSendEventGlobalNodeData &);
    void Exit(const ::NRadEngine::SSendEventGlobalNodeData &);
    unsigned int Update(const ::NRadEngine::SSendEventGlobalNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSendEventGlobalNode) == 8, "sizeof NRadEngine::CSendEventGlobalNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSendEventGlobalNodeData::SSendEventGlobalNodeData() : name(::NRadEngine::kEmptySymbol), actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol) {}
}
