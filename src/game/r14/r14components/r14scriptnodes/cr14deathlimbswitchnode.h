#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14DeathLimbSwitchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14DeathLimbSwitchNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14DeathLimbSwitchNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14DeathLimbSwitchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14DeathLimbSwitchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DeathLimbSwitchNode) == 8, "sizeof NRadEngine::NRadGame::CR14DeathLimbSwitchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14DeathLimbSwitchNodeData::SR14DeathLimbSwitchNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14DeathLimbSwitchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
