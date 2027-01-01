#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveCompleteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveCompleteNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int objectiveid;
    unsigned int completeallsecondaries;
    SR14SetObjectiveCompleteNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(objectiveid);
        RAD_INSPECT(completeallsecondaries);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData, objectiveid) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData::objectiveid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData, completeallsecondaries) == 12, "offsetof NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData::completeallsecondaries");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveCompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveCompleteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveCompleteNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveCompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveCompleteNodeData::SR14SetObjectiveCompleteNodeData() { objectivename = ::NRadEngine::kEmptySymbol; objectiveid = 0xffffffff; completeallsecondaries = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
