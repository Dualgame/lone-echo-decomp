#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14HackWaitForPowerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14HackWaitForPowerNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 powercomponent;
    float power;
    unsigned int greaterthan;
    SR14HackWaitForPowerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(powercomponent);
        RAD_INSPECT(power);
        RAD_INSPECT(greaterthan);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14HackWaitForPowerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14HackWaitForPowerNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData, powercomponent) == 8, "offsetof NRadEngine::NRadGame::SR14HackWaitForPowerNodeData::powercomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData, power) == 16, "offsetof NRadEngine::NRadGame::SR14HackWaitForPowerNodeData::power");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData, greaterthan) == 20, "offsetof NRadEngine::NRadGame::SR14HackWaitForPowerNodeData::greaterthan");
namespace NRadEngine { namespace NRadGame {
class CR14HackWaitForPowerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14HackWaitForPowerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HackWaitForPowerNode) == 8, "sizeof NRadEngine::NRadGame::CR14HackWaitForPowerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14HackWaitForPowerNodeData::SR14HackWaitForPowerNodeData() { actor = ::NRadEngine::kEmptySymbol; powercomponent = ::NRadEngine::kEmptySymbol; power = 0.0f; greaterthan = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
