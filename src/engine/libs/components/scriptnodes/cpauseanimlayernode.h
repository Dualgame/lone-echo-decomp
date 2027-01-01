#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SPauseAnimLayerNodeData; }
namespace NRadEngine {
struct SPauseAnimLayerNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 layer;
    unsigned int resume;
    ::NRadEngine::SPad<4> pad_;
    SPauseAnimLayerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(layer);
        RAD_INSPECT(resume);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SPauseAnimLayerNodeData) == 32, "sizeof NRadEngine::SPauseAnimLayerNodeData");
static_assert(offsetof(::NRadEngine::SPauseAnimLayerNodeData, actorname) == 0, "offsetof NRadEngine::SPauseAnimLayerNodeData::actorname");
static_assert(offsetof(::NRadEngine::SPauseAnimLayerNodeData, componentname) == 8, "offsetof NRadEngine::SPauseAnimLayerNodeData::componentname");
static_assert(offsetof(::NRadEngine::SPauseAnimLayerNodeData, layer) == 16, "offsetof NRadEngine::SPauseAnimLayerNodeData::layer");
static_assert(offsetof(::NRadEngine::SPauseAnimLayerNodeData, resume) == 24, "offsetof NRadEngine::SPauseAnimLayerNodeData::resume");
static_assert(offsetof(::NRadEngine::SPauseAnimLayerNodeData, pad_) == 28, "offsetof NRadEngine::SPauseAnimLayerNodeData::pad_");
namespace NRadEngine {
class CPauseAnimLayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CPauseAnimLayerNode();
    void Enter(const ::NRadEngine::SPauseAnimLayerNodeData &);
    void Exit(const ::NRadEngine::SPauseAnimLayerNodeData &);
    unsigned int Update(const ::NRadEngine::SPauseAnimLayerNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPauseAnimLayerNode) == 8, "sizeof NRadEngine::CPauseAnimLayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SPauseAnimLayerNodeData::SPauseAnimLayerNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; resume = 1; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPauseAnimLayerNode::CPauseAnimLayerNode() {}
