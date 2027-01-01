#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveActiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveActiveNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int objectiveid;
    unsigned int showmarker;
    ::NRadEngine::CSymbol64 targetactor;
    SR14SetObjectiveActiveNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(objectiveid);
        RAD_INSPECT(showmarker);
        RAD_INSPECT(targetactor);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData, objectiveid) == 16, "offsetof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData::objectiveid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData, showmarker) == 20, "offsetof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData::showmarker");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData, targetactor) == 24, "offsetof NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData::targetactor");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveActiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveActiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveActiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveActiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveActiveNodeData::SR14SetObjectiveActiveNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; objectiveid = 0xffffffff; showmarker = 0; targetactor = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
