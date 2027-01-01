#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CinObjectiveBlockUntilPlayNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CinObjectiveBlockUntilPlayNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14CinObjectiveBlockUntilPlayNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveBlockUntilPlayNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CinObjectiveBlockUntilPlayNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveBlockUntilPlayNode) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveBlockUntilPlayNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CinObjectiveBlockUntilPlayNodeData::SR14CinObjectiveBlockUntilPlayNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CinObjectiveBlockUntilPlayNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
