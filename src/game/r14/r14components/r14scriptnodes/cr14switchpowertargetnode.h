#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SwitchPowerTargetNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SwitchPowerTargetNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    __int64 group;
    SR14SwitchPowerTargetNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(group);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData, group) == 16, "offsetof NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData::group");
namespace NRadEngine { namespace NRadGame {
class CR14SwitchPowerTargetNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SwitchPowerTargetNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SwitchPowerTargetNode) == 8, "sizeof NRadEngine::NRadGame::CR14SwitchPowerTargetNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SwitchPowerTargetNodeData::SR14SwitchPowerTargetNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), group(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
