#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetCinObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetCinObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14ResetCinObjectiveNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14ResetCinObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetCinObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetCinObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetCinObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetCinObjectiveNodeData::SR14ResetCinObjectiveNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ResetCinObjectiveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
