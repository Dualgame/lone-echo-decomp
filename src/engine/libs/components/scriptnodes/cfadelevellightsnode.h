#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SFadeLevelLightsNodeData; }
namespace NRadEngine {
struct SFadeLevelLightsNodeData {
public:
    ::NRadEngine::CSymbol64 levelname;
    ::NRadEngine::CSymbol64 setname;
    unsigned int fadein;
    float fadetime;
    SFadeLevelLightsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(levelname);
        RAD_INSPECT(setname);
        RAD_INSPECT(fadein);
        RAD_INSPECT(fadetime);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SFadeLevelLightsNodeData) == 24, "sizeof NRadEngine::SFadeLevelLightsNodeData");
static_assert(offsetof(::NRadEngine::SFadeLevelLightsNodeData, levelname) == 0, "offsetof NRadEngine::SFadeLevelLightsNodeData::levelname");
static_assert(offsetof(::NRadEngine::SFadeLevelLightsNodeData, setname) == 8, "offsetof NRadEngine::SFadeLevelLightsNodeData::setname");
static_assert(offsetof(::NRadEngine::SFadeLevelLightsNodeData, fadein) == 16, "offsetof NRadEngine::SFadeLevelLightsNodeData::fadein");
static_assert(offsetof(::NRadEngine::SFadeLevelLightsNodeData, fadetime) == 20, "offsetof NRadEngine::SFadeLevelLightsNodeData::fadetime");
namespace NRadEngine {
class CFadeLevelLightsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CFadeLevelLightsNode();
    void Enter(const ::NRadEngine::SFadeLevelLightsNodeData &);
    void Exit(const ::NRadEngine::SFadeLevelLightsNodeData &);
    unsigned int Update(const ::NRadEngine::SFadeLevelLightsNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CFadeLevelLightsNode) == 8, "sizeof NRadEngine::CFadeLevelLightsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CFadeLevelLightsNode::CFadeLevelLightsNode() {}
inline NRadEngine::SFadeLevelLightsNodeData::SFadeLevelLightsNodeData() { levelname = setname = ::NRadEngine::kEmptySymbol; fadein = 1; fadetime = 0.0f; }
