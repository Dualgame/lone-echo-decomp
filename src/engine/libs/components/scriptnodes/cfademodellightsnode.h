#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SFadeModelLightsNodeData; }
namespace NRadEngine {
struct SFadeModelLightsNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 setname;
    unsigned int fadein;
    float fadetime;
    SFadeModelLightsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(setname);
        RAD_INSPECT(fadein);
        RAD_INSPECT(fadetime);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SFadeModelLightsNodeData) == 32, "sizeof NRadEngine::SFadeModelLightsNodeData");
static_assert(offsetof(::NRadEngine::SFadeModelLightsNodeData, actorname) == 0, "offsetof NRadEngine::SFadeModelLightsNodeData::actorname");
static_assert(offsetof(::NRadEngine::SFadeModelLightsNodeData, componentname) == 8, "offsetof NRadEngine::SFadeModelLightsNodeData::componentname");
static_assert(offsetof(::NRadEngine::SFadeModelLightsNodeData, setname) == 16, "offsetof NRadEngine::SFadeModelLightsNodeData::setname");
static_assert(offsetof(::NRadEngine::SFadeModelLightsNodeData, fadein) == 24, "offsetof NRadEngine::SFadeModelLightsNodeData::fadein");
static_assert(offsetof(::NRadEngine::SFadeModelLightsNodeData, fadetime) == 28, "offsetof NRadEngine::SFadeModelLightsNodeData::fadetime");
namespace NRadEngine {
class CFadeModelLightsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CFadeModelLightsNode();
    void Enter(const ::NRadEngine::SFadeModelLightsNodeData &);
    void Exit(const ::NRadEngine::SFadeModelLightsNodeData &);
    unsigned int Update(const ::NRadEngine::SFadeModelLightsNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CFadeModelLightsNode) == 8, "sizeof NRadEngine::CFadeModelLightsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CFadeModelLightsNode::CFadeModelLightsNode() {}
inline NRadEngine::SFadeModelLightsNodeData::SFadeModelLightsNodeData() { actorname = componentname = setname = ::NRadEngine::kEmptySymbol; fadein = 1; fadetime = 0.0f; }
