#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLevelLightIntensityNodeData; }
namespace NRadEngine {
struct SSetLevelLightIntensityNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 light;
    float intensity;
    unsigned int hex;
    SSetLevelLightIntensityNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(light);
        RAD_INSPECT(intensity);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLevelLightIntensityNodeData) == 24, "sizeof NRadEngine::SSetLevelLightIntensityNodeData");
static_assert(offsetof(::NRadEngine::SSetLevelLightIntensityNodeData, level) == 0, "offsetof NRadEngine::SSetLevelLightIntensityNodeData::level");
static_assert(offsetof(::NRadEngine::SSetLevelLightIntensityNodeData, light) == 8, "offsetof NRadEngine::SSetLevelLightIntensityNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLevelLightIntensityNodeData, intensity) == 16, "offsetof NRadEngine::SSetLevelLightIntensityNodeData::intensity");
static_assert(offsetof(::NRadEngine::SSetLevelLightIntensityNodeData, hex) == 20, "offsetof NRadEngine::SSetLevelLightIntensityNodeData::hex");
namespace NRadEngine {
class CSetLevelLightIntensityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLevelLightIntensityNode();
    void Enter(const ::NRadEngine::SSetLevelLightIntensityNodeData &);
    void Exit(const ::NRadEngine::SSetLevelLightIntensityNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLevelLightIntensityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLevelLightIntensityNode) == 8, "sizeof NRadEngine::CSetLevelLightIntensityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetLevelLightIntensityNode::CSetLevelLightIntensityNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetLevelLightIntensityNodeData::SSetLevelLightIntensityNodeData() { level = light = ::NRadEngine::kEmptySymbol; intensity = 1.0f; hex = 0; }
