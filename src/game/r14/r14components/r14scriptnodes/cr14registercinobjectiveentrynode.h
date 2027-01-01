#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RegisterCinObjectiveEntryNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RegisterCinObjectiveEntryNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14RegisterCinObjectiveEntryNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14RegisterCinObjectiveEntryNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RegisterCinObjectiveEntryNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RegisterCinObjectiveEntryNode) == 8, "sizeof NRadEngine::NRadGame::CR14RegisterCinObjectiveEntryNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RegisterCinObjectiveEntryNodeData::SR14RegisterCinObjectiveEntryNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RegisterCinObjectiveEntryNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
