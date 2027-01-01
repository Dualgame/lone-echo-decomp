#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14TransferPowerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14TransferPowerNodeData {
public:
    ::NRadEngine::CSymbol64 sourceactor;
    ::NRadEngine::CSymbol64 sourcecomponent;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    float amount;
    unsigned int discrete;
    SR14TransferPowerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(sourceactor);
        RAD_INSPECT(sourcecomponent);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targetcomponent);
        RAD_INSPECT(amount);
        RAD_INSPECT(discrete);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TransferPowerNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14TransferPowerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, sourceactor) == 0, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::sourceactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, sourcecomponent) == 8, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::sourcecomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, targetactor) == 16, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, targetcomponent) == 24, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::targetcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, amount) == 32, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::amount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TransferPowerNodeData, discrete) == 36, "offsetof NRadEngine::NRadGame::SR14TransferPowerNodeData::discrete");
namespace NRadEngine { namespace NRadGame {
class CR14TransferPowerNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hsource;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> htarget;
    CR14TransferPowerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14TransferPowerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14TransferPowerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14TransferPowerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TransferPowerNode) == 104, "sizeof NRadEngine::NRadGame::CR14TransferPowerNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TransferPowerNode, hsource) == 8, "offsetof NRadEngine::NRadGame::CR14TransferPowerNode::hsource");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TransferPowerNode, htarget) == 56, "offsetof NRadEngine::NRadGame::CR14TransferPowerNode::htarget");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14TransferPowerNodeData::SR14TransferPowerNodeData() { sourceactor = ::NRadEngine::kEmptySymbol; sourcecomponent = ::NRadEngine::kEmptySymbol; targetactor = ::NRadEngine::kEmptySymbol; targetcomponent = ::NRadEngine::kEmptySymbol; amount = 0.0f; discrete = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
