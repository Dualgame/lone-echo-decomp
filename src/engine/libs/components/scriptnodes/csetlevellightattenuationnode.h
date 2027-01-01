#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLevelLightAttenuationNodeData; }
namespace NRadEngine {
struct SSetLevelLightAttenuationNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 light;
    float attenuation;
    unsigned int hex;
    SSetLevelLightAttenuationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(light);
        RAD_INSPECT(attenuation);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLevelLightAttenuationNodeData) == 24, "sizeof NRadEngine::SSetLevelLightAttenuationNodeData");
static_assert(offsetof(::NRadEngine::SSetLevelLightAttenuationNodeData, level) == 0, "offsetof NRadEngine::SSetLevelLightAttenuationNodeData::level");
static_assert(offsetof(::NRadEngine::SSetLevelLightAttenuationNodeData, light) == 8, "offsetof NRadEngine::SSetLevelLightAttenuationNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLevelLightAttenuationNodeData, attenuation) == 16, "offsetof NRadEngine::SSetLevelLightAttenuationNodeData::attenuation");
static_assert(offsetof(::NRadEngine::SSetLevelLightAttenuationNodeData, hex) == 20, "offsetof NRadEngine::SSetLevelLightAttenuationNodeData::hex");
namespace NRadEngine {
class CSetLevelLightAttenuationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLevelLightAttenuationNode();
    void Enter(const ::NRadEngine::SSetLevelLightAttenuationNodeData &);
    void Exit(const ::NRadEngine::SSetLevelLightAttenuationNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLevelLightAttenuationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLevelLightAttenuationNode) == 8, "sizeof NRadEngine::CSetLevelLightAttenuationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetLevelLightAttenuationNode::CSetLevelLightAttenuationNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetLevelLightAttenuationNodeData::SSetLevelLightAttenuationNodeData() { level = light = ::NRadEngine::kEmptySymbol; attenuation = 1.0f; hex = 0; }
