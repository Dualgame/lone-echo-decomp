#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveUIViewedNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveUIViewedNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int viewed;
    ::NRadEngine::SPad<4> pad_;
    SR14SetObjectiveUIViewedNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(viewed);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData, viewed) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData::viewed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveUIViewedNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveUIViewedNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveUIViewedNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveUIViewedNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveUIViewedNodeData::SR14SetObjectiveUIViewedNodeData() { objectivename = ::NRadEngine::kEmptySymbol; viewed = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
