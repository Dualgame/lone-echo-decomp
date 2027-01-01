#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableComponentsNodeData; }
namespace NRadEngine {
struct SEnableComponentsNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 type;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableComponentsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(type);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableComponentsNodeData) == 24, "sizeof NRadEngine::SEnableComponentsNodeData");
static_assert(offsetof(::NRadEngine::SEnableComponentsNodeData, actor) == 0, "offsetof NRadEngine::SEnableComponentsNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableComponentsNodeData, type) == 8, "offsetof NRadEngine::SEnableComponentsNodeData::type");
static_assert(offsetof(::NRadEngine::SEnableComponentsNodeData, enable) == 16, "offsetof NRadEngine::SEnableComponentsNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableComponentsNodeData, pad_) == 20, "offsetof NRadEngine::SEnableComponentsNodeData::pad_");
namespace NRadEngine {
class CEnableComponentsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableComponentsNode();
    void Enter(const ::NRadEngine::SEnableComponentsNodeData &);
    void Exit(const ::NRadEngine::SEnableComponentsNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableComponentsNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableComponentsNode) == 8, "sizeof NRadEngine::CEnableComponentsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
}

inline NRadEngine::SEnableComponentsNodeData::SEnableComponentsNodeData() { enable = 0; }
