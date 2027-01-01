#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableComponentNodeData; }
namespace NRadEngine {
struct SEnableComponentNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CSymbol64 component;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableComponentNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(type);
        RAD_INSPECT(component);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableComponentNodeData) == 32, "sizeof NRadEngine::SEnableComponentNodeData");
static_assert(offsetof(::NRadEngine::SEnableComponentNodeData, actor) == 0, "offsetof NRadEngine::SEnableComponentNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableComponentNodeData, type) == 8, "offsetof NRadEngine::SEnableComponentNodeData::type");
static_assert(offsetof(::NRadEngine::SEnableComponentNodeData, component) == 16, "offsetof NRadEngine::SEnableComponentNodeData::component");
static_assert(offsetof(::NRadEngine::SEnableComponentNodeData, enable) == 24, "offsetof NRadEngine::SEnableComponentNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableComponentNodeData, pad_) == 28, "offsetof NRadEngine::SEnableComponentNodeData::pad_");
namespace NRadEngine {
class CEnableComponentNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableComponentNode();
    void Enter(const ::NRadEngine::SEnableComponentNodeData &);
    void Exit(const ::NRadEngine::SEnableComponentNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableComponentNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableComponentNode) == 8, "sizeof NRadEngine::CEnableComponentNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
}

inline NRadEngine::SEnableComponentNodeData::SEnableComponentNodeData() { enable = 0; }
