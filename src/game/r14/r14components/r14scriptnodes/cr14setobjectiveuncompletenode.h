#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveUncompleteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveUncompleteNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14SetObjectiveUncompleteNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveUncompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveUncompleteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveUncompleteNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveUncompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveUncompleteNodeData::SR14SetObjectiveUncompleteNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetObjectiveUncompleteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
