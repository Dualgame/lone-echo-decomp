#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SShowLevelLightNodeData; }
namespace NRadEngine {
struct SShowLevelLightNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 light;
    unsigned int show;
    unsigned int hex;
    SShowLevelLightNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(light);
        RAD_INSPECT(show);
        RAD_INSPECT(hex);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SShowLevelLightNodeData) == 24, "sizeof NRadEngine::SShowLevelLightNodeData");
static_assert(offsetof(::NRadEngine::SShowLevelLightNodeData, level) == 0, "offsetof NRadEngine::SShowLevelLightNodeData::level");
static_assert(offsetof(::NRadEngine::SShowLevelLightNodeData, light) == 8, "offsetof NRadEngine::SShowLevelLightNodeData::light");
static_assert(offsetof(::NRadEngine::SShowLevelLightNodeData, show) == 16, "offsetof NRadEngine::SShowLevelLightNodeData::show");
static_assert(offsetof(::NRadEngine::SShowLevelLightNodeData, hex) == 20, "offsetof NRadEngine::SShowLevelLightNodeData::hex");
namespace NRadEngine {
class CShowLevelLightNode : public ::NRadEngine::CComponentScriptNode {
public:
    CShowLevelLightNode();
    void Enter(const ::NRadEngine::SShowLevelLightNodeData &);
    void Exit(const ::NRadEngine::SShowLevelLightNodeData &);
    unsigned int Update(const ::NRadEngine::SShowLevelLightNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CShowLevelLightNode) == 8, "sizeof NRadEngine::CShowLevelLightNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SShowLevelLightNodeData::SShowLevelLightNodeData() { level = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; show = 1; hex = 0; }
}

inline NRadEngine::CShowLevelLightNode::CShowLevelLightNode() : ::NRadEngine::CComponentScriptNode() {}
