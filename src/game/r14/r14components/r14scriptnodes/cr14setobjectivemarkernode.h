#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveMarkerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveMarkerNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned __int64 markertarget;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    SR14SetObjectiveMarkerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(markertarget);
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData, markertarget) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData::markertarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData, actor) == 16, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData, component) == 24, "offsetof NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData::component");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveMarkerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveMarkerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveMarkerNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveMarkerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveMarkerNodeData::SR14SetObjectiveMarkerNodeData() { objectivename = ::NRadEngine::kEmptySymbol; markertarget = 0; actor = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
