#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetModelLightIntensityNodeData; }
namespace NRadEngine {
struct SSetModelLightIntensityNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 light;
    float intensity;
    unsigned int hex;
    SSetModelLightIntensityNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(light);
        RAD_INSPECT(intensity);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetModelLightIntensityNodeData) == 32, "sizeof NRadEngine::SSetModelLightIntensityNodeData");
static_assert(offsetof(::NRadEngine::SSetModelLightIntensityNodeData, actor) == 0, "offsetof NRadEngine::SSetModelLightIntensityNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetModelLightIntensityNodeData, model) == 8, "offsetof NRadEngine::SSetModelLightIntensityNodeData::model");
static_assert(offsetof(::NRadEngine::SSetModelLightIntensityNodeData, light) == 16, "offsetof NRadEngine::SSetModelLightIntensityNodeData::light");
static_assert(offsetof(::NRadEngine::SSetModelLightIntensityNodeData, intensity) == 24, "offsetof NRadEngine::SSetModelLightIntensityNodeData::intensity");
static_assert(offsetof(::NRadEngine::SSetModelLightIntensityNodeData, hex) == 28, "offsetof NRadEngine::SSetModelLightIntensityNodeData::hex");
namespace NRadEngine {
class CSetModelLightIntensityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetModelLightIntensityNode();
    void Enter(const ::NRadEngine::SSetModelLightIntensityNodeData &);
    void Exit(const ::NRadEngine::SSetModelLightIntensityNodeData &);
    unsigned int Update(const ::NRadEngine::SSetModelLightIntensityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetModelLightIntensityNode) == 8, "sizeof NRadEngine::CSetModelLightIntensityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetModelLightIntensityNode::CSetModelLightIntensityNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetModelLightIntensityNodeData::SSetModelLightIntensityNodeData() { actor = model = light = ::NRadEngine::kEmptySymbol; intensity = 1.0f; hex = 0; }
