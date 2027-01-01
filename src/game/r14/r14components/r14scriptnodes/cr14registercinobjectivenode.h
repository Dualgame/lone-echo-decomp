#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RegisterCinObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RegisterCinObjectiveNodeData {
    struct SR14ObjectiveDependency {
    public:
        ::NRadEngine::CSymbol64 objectivename;
        SR14ObjectiveDependency();
    template <class T0> int Inspect(T0 &);
    };
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int playrequiresdependencies;
    unsigned int playrequiresnode;
    unsigned int playrequiresexpression;
    unsigned int nodecaninterrupt;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency,10> playdependencies;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency,10> interruptobjs;
    SR14RegisterCinObjectiveNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency) == 8, "sizeof ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency, objectivename) == 0, "offsetof ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency::objectivename");
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData) == 200, "sizeof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, playrequiresdependencies) == 8, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::playrequiresdependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, playrequiresnode) == 12, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::playrequiresnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, playrequiresexpression) == 16, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::playrequiresexpression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, nodecaninterrupt) == 20, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::nodecaninterrupt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, playdependencies) == 24, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::playdependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData, interruptobjs) == 112, "offsetof NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::interruptobjs");
namespace NRadEngine { namespace NRadGame {
class CR14RegisterCinObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RegisterCinObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RegisterCinObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14RegisterCinObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency::SR14ObjectiveDependency() : objectivename(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RegisterCinObjectiveNodeData::SR14ObjectiveDependency::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RegisterCinObjectiveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    RAD_INSPECT(playrequiresdependencies);
    RAD_INSPECT(playrequiresnode);
    RAD_INSPECT(playrequiresexpression);
    RAD_INSPECT(nodecaninterrupt);
    RAD_INSPECT_TABLE(playdependencies, "playdependencies");
    RAD_INSPECT_TABLE(interruptobjs, "interruptobjs");
    return 0;
}
}}

inline NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData::SR14RegisterCinObjectiveNodeData() : objectivename(::NRadEngine::kEmptySymbol), playrequiresdependencies(0), playrequiresnode(0), playrequiresexpression(0), nodecaninterrupt(0) {}
