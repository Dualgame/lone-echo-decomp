#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetPowerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetPowerNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float power;
    unsigned int increment;
    SR14SetPowerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(power);
        RAD_INSPECT(increment);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetPowerNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14SetPowerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetPowerNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetPowerNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetPowerNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetPowerNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetPowerNodeData, power) == 16, "offsetof NRadEngine::NRadGame::SR14SetPowerNodeData::power");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetPowerNodeData, increment) == 20, "offsetof NRadEngine::NRadGame::SR14SetPowerNodeData::increment");
namespace NRadEngine { namespace NRadGame {
class CR14SetPowerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetPowerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetPowerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetPowerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetPowerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetPowerNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetPowerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetPowerNodeData::SR14SetPowerNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), power(0.0f), increment(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
