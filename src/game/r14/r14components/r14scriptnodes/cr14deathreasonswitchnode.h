#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14DeathReasonSwitchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14DeathReasonSwitchNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14DeathReasonSwitchNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14DeathReasonSwitchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14DeathReasonSwitchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DeathReasonSwitchNode) == 8, "sizeof NRadEngine::NRadGame::CR14DeathReasonSwitchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14DeathReasonSwitchNodeData::SR14DeathReasonSwitchNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14DeathReasonSwitchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
