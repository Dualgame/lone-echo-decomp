#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetModelLightAttenuationNodeData; }
namespace NRadEngine {
struct SSetModelLightAttenuationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 light;
    float attenuation;
    unsigned int hex;
    SSetModelLightAttenuationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(light);
        RAD_INSPECT(attenuation);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetModelLightAttenuationNodeData) == 32, "sizeof NRadEngine::SSetModelLightAttenuationNodeData");
static_assert(offsetof(::NRadEngine::SSetModelLightAttenuationNodeData, actor) == 0, "offsetof NRadEngine::SSetModelLightAttenuationNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetModelLightAttenuationNodeData, model) == 8, "offsetof NRadEngine::SSetModelLightAttenuationNodeData::model");
static_assert(offsetof(::NRadEngine::SSetModelLightAttenuationNodeData, light) == 16, "offsetof NRadEngine::SSetModelLightAttenuationNodeData::light");
static_assert(offsetof(::NRadEngine::SSetModelLightAttenuationNodeData, attenuation) == 24, "offsetof NRadEngine::SSetModelLightAttenuationNodeData::attenuation");
static_assert(offsetof(::NRadEngine::SSetModelLightAttenuationNodeData, hex) == 28, "offsetof NRadEngine::SSetModelLightAttenuationNodeData::hex");
namespace NRadEngine {
class CSetModelLightAttenuationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetModelLightAttenuationNode();
    void Enter(const ::NRadEngine::SSetModelLightAttenuationNodeData &);
    void Exit(const ::NRadEngine::SSetModelLightAttenuationNodeData &);
    unsigned int Update(const ::NRadEngine::SSetModelLightAttenuationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetModelLightAttenuationNode) == 8, "sizeof NRadEngine::CSetModelLightAttenuationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetModelLightAttenuationNode::CSetModelLightAttenuationNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetModelLightAttenuationNodeData::SSetModelLightAttenuationNodeData() { actor = model = light = ::NRadEngine::kEmptySymbol; attenuation = 1.0f; hex = 0; }
