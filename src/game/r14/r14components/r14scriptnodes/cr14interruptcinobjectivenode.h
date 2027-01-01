#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14InterruptCinObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14InterruptCinObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14InterruptCinObjectiveNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14InterruptCinObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14InterruptCinObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14InterruptCinObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InterruptCinObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14InterruptCinObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14InterruptCinObjectiveNodeData::SR14InterruptCinObjectiveNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InterruptCinObjectiveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
