#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14AddObjectiveToComputerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14AddObjectiveToComputerNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14AddObjectiveToComputerNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14AddObjectiveToComputerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14AddObjectiveToComputerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AddObjectiveToComputerNode) == 8, "sizeof NRadEngine::NRadGame::CR14AddObjectiveToComputerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AddObjectiveToComputerNodeData::SR14AddObjectiveToComputerNodeData() : objectivename(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14AddObjectiveToComputerNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
