#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLevelLightColorNodeData; }
namespace NRadEngine {
struct SSetLevelLightColorNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 light;
    float r;
    float g;
    float b;
    unsigned int hex;
    SSetLevelLightColorNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(light);
        RAD_INSPECT(r);
        RAD_INSPECT(g);
        RAD_INSPECT(b);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLevelLightColorNodeData) == 32, "sizeof NRadEngine::SSetLevelLightColorNodeData");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, level) == 0, "offsetof NRadEngine::SSetLevelLightColorNodeData::level");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, light) == 8, "offsetof NRadEngine::SSetLevelLightColorNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, r) == 16, "offsetof NRadEngine::SSetLevelLightColorNodeData::r");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, g) == 20, "offsetof NRadEngine::SSetLevelLightColorNodeData::g");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, b) == 24, "offsetof NRadEngine::SSetLevelLightColorNodeData::b");
static_assert(offsetof(::NRadEngine::SSetLevelLightColorNodeData, hex) == 28, "offsetof NRadEngine::SSetLevelLightColorNodeData::hex");
namespace NRadEngine {
class CSetLevelLightColorNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLevelLightColorNode();
    void Enter(const ::NRadEngine::SSetLevelLightColorNodeData &);
    void Exit(const ::NRadEngine::SSetLevelLightColorNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLevelLightColorNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLevelLightColorNode) == 8, "sizeof NRadEngine::CSetLevelLightColorNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetLevelLightColorNode::CSetLevelLightColorNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::SSetLevelLightColorNodeData::SSetLevelLightColorNodeData() { level = light = ::NRadEngine::kEmptySymbol; r = g = b = 1.0f; hex = 0; }
