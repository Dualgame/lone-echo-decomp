#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSendEventNodeData; }
namespace NRadEngine {
struct SSendEventNodeData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    SSendEventNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSendEventNodeData) == 24, "sizeof NRadEngine::SSendEventNodeData");
static_assert(offsetof(::NRadEngine::SSendEventNodeData, name) == 0, "offsetof NRadEngine::SSendEventNodeData::name");
static_assert(offsetof(::NRadEngine::SSendEventNodeData, actor) == 8, "offsetof NRadEngine::SSendEventNodeData::actor");
static_assert(offsetof(::NRadEngine::SSendEventNodeData, component) == 16, "offsetof NRadEngine::SSendEventNodeData::component");
namespace NRadEngine {
class CSendEventNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSendEventNode();
    void Enter(const ::NRadEngine::SSendEventNodeData &);
    void Exit(const ::NRadEngine::SSendEventNodeData &);
    unsigned int Update(const ::NRadEngine::SSendEventNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSendEventNode) == 8, "sizeof NRadEngine::CSendEventNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSendEventNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
inline SSendEventNodeData::SSendEventNodeData() : name(::NRadEngine::kEmptySymbol), actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol) {}
}
