#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SClearLayerNodeData; }
namespace NRadEngine {
struct SClearLayerNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 layer;
    int cleartime;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 blendcurvestyle;
    float blendcurvep;
    float blendcurves;
    SClearLayerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(layer);
        RAD_INSPECT(cleartime);
        RAD_INSPECT(pad_);
        RAD_INSPECT(blendcurvestyle);
        RAD_INSPECT(blendcurvep);
        RAD_INSPECT(blendcurves);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SClearLayerNodeData) == 48, "sizeof NRadEngine::SClearLayerNodeData");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, actorname) == 0, "offsetof NRadEngine::SClearLayerNodeData::actorname");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, componentname) == 8, "offsetof NRadEngine::SClearLayerNodeData::componentname");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, layer) == 16, "offsetof NRadEngine::SClearLayerNodeData::layer");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, cleartime) == 24, "offsetof NRadEngine::SClearLayerNodeData::cleartime");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, pad_) == 28, "offsetof NRadEngine::SClearLayerNodeData::pad_");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, blendcurvestyle) == 32, "offsetof NRadEngine::SClearLayerNodeData::blendcurvestyle");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, blendcurvep) == 40, "offsetof NRadEngine::SClearLayerNodeData::blendcurvep");
static_assert(offsetof(::NRadEngine::SClearLayerNodeData, blendcurves) == 44, "offsetof NRadEngine::SClearLayerNodeData::blendcurves");
namespace NRadEngine {
class CClearLayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CClearLayerNode();
    void Enter(const ::NRadEngine::SClearLayerNodeData &);
    void Exit(const ::NRadEngine::SClearLayerNodeData &);
    unsigned int Update(const ::NRadEngine::SClearLayerNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CClearLayerNode) == 8, "sizeof NRadEngine::CClearLayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SClearLayerNodeData::SClearLayerNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; layer = ::NRadEngine::kEmptySymbol; blendcurvestyle = ::NRadEngine::kEmptySymbol; cleartime = 0; blendcurvep = 0.0f; blendcurves = 0.0f; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CClearLayerNode::CClearLayerNode() {}
