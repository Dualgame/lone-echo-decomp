#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SShowModelLightNodeData; }
namespace NRadEngine {
struct SShowModelLightNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 light;
    unsigned int show;
    unsigned int hex;
    SShowModelLightNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(light);
        RAD_INSPECT(show);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SShowModelLightNodeData) == 32, "sizeof NRadEngine::SShowModelLightNodeData");
static_assert(offsetof(::NRadEngine::SShowModelLightNodeData, actor) == 0, "offsetof NRadEngine::SShowModelLightNodeData::actor");
static_assert(offsetof(::NRadEngine::SShowModelLightNodeData, model) == 8, "offsetof NRadEngine::SShowModelLightNodeData::model");
static_assert(offsetof(::NRadEngine::SShowModelLightNodeData, light) == 16, "offsetof NRadEngine::SShowModelLightNodeData::light");
static_assert(offsetof(::NRadEngine::SShowModelLightNodeData, show) == 24, "offsetof NRadEngine::SShowModelLightNodeData::show");
static_assert(offsetof(::NRadEngine::SShowModelLightNodeData, hex) == 28, "offsetof NRadEngine::SShowModelLightNodeData::hex");
namespace NRadEngine {
class CShowModelLightNode : public ::NRadEngine::CComponentScriptNode {
public:
    CShowModelLightNode();
    void Enter(const ::NRadEngine::SShowModelLightNodeData &);
    void Exit(const ::NRadEngine::SShowModelLightNodeData &);
    unsigned int Update(const ::NRadEngine::SShowModelLightNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CShowModelLightNode) == 8, "sizeof NRadEngine::CShowModelLightNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CShowModelLightNode::CShowModelLightNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SShowModelLightNodeData::SShowModelLightNodeData() { actor = model = light = ::NRadEngine::kEmptySymbol; show = 0; hex = 0; }
