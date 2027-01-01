#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveMarkerVisibilityNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveMarkerVisibilityNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int objectiveid;
    unsigned int showmarker;
    SR14SetObjectiveMarkerVisibilityNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(objectiveid);
        RAD_INSPECT(showmarker);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData, objectiveid) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData::objectiveid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData, showmarker) == 12, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData::showmarker");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveMarkerVisibilityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveMarkerVisibilityNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveMarkerVisibilityNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveMarkerVisibilityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveMarkerVisibilityNodeData::SR14SetObjectiveMarkerVisibilityNodeData() { objectivename = ::NRadEngine::kEmptySymbol; objectiveid = 0xffffffff; showmarker = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
