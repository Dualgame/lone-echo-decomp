#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RemoveObjectiveFromComputerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RemoveObjectiveFromComputerNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14RemoveObjectiveFromComputerNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14RemoveObjectiveFromComputerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RemoveObjectiveFromComputerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemoveObjectiveFromComputerNode) == 8, "sizeof NRadEngine::NRadGame::CR14RemoveObjectiveFromComputerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RemoveObjectiveFromComputerNodeData::SR14RemoveObjectiveFromComputerNodeData() : objectivename(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RemoveObjectiveFromComputerNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
