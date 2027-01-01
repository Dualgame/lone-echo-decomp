#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14AllowObjectiveInArmComputerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14AllowObjectiveInArmComputerNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int allow;
    ::NRadEngine::SPad<4> pad_;
    SR14AllowObjectiveInArmComputerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(allow);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData, allow) == 8, "offsetof NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData::allow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14AllowObjectiveInArmComputerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14AllowObjectiveInArmComputerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AllowObjectiveInArmComputerNode) == 8, "sizeof NRadEngine::NRadGame::CR14AllowObjectiveInArmComputerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AllowObjectiveInArmComputerNodeData::SR14AllowObjectiveInArmComputerNodeData() { objectivename = ::NRadEngine::kEmptySymbol; allow = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
