#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetModelLightColorNodeData; }
namespace NRadEngine {
struct SSetModelLightColorNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 light;
    float r;
    float g;
    float b;
    unsigned int hex;
    SSetModelLightColorNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(light);
        RAD_INSPECT(r);
        RAD_INSPECT(g);
        RAD_INSPECT(b);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetModelLightColorNodeData) == 40, "sizeof NRadEngine::SSetModelLightColorNodeData");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, actor) == 0, "offsetof NRadEngine::SSetModelLightColorNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, model) == 8, "offsetof NRadEngine::SSetModelLightColorNodeData::model");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, light) == 16, "offsetof NRadEngine::SSetModelLightColorNodeData::light");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, r) == 24, "offsetof NRadEngine::SSetModelLightColorNodeData::r");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, g) == 28, "offsetof NRadEngine::SSetModelLightColorNodeData::g");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, b) == 32, "offsetof NRadEngine::SSetModelLightColorNodeData::b");
static_assert(offsetof(::NRadEngine::SSetModelLightColorNodeData, hex) == 36, "offsetof NRadEngine::SSetModelLightColorNodeData::hex");
namespace NRadEngine {
class CSetModelLightColorNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetModelLightColorNode();
    void Enter(const ::NRadEngine::SSetModelLightColorNodeData &);
    void Exit(const ::NRadEngine::SSetModelLightColorNodeData &);
    unsigned int Update(const ::NRadEngine::SSetModelLightColorNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetModelLightColorNode) == 8, "sizeof NRadEngine::CSetModelLightColorNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetModelLightColorNode::CSetModelLightColorNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetModelLightColorNodeData::SSetModelLightColorNodeData() { actor = model = light = ::NRadEngine::kEmptySymbol; r = g = b = 1.0f; hex = 0; }
