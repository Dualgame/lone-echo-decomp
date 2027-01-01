#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14PlayCinObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14PlayCinObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14PlayCinObjectiveNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14PlayCinObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14PlayCinObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14PlayCinObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayCinObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14PlayCinObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14PlayCinObjectiveNodeData::SR14PlayCinObjectiveNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PlayCinObjectiveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
