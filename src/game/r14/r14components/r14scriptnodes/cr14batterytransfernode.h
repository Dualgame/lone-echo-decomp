#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14BatteryTransferNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14BatteryTransferNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float transferrate;
    ::NRadEngine::SPad<4> pad_;
    SR14BatteryTransferNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(transferrate);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BatteryTransferNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14BatteryTransferNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryTransferNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14BatteryTransferNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryTransferNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14BatteryTransferNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryTransferNodeData, transferrate) == 16, "offsetof NRadEngine::NRadGame::SR14BatteryTransferNodeData::transferrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryTransferNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14BatteryTransferNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14BatteryTransferNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14BatteryTransferNode();
    void Enter(const ::NRadEngine::NRadGame::SR14BatteryTransferNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14BatteryTransferNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14BatteryTransferNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryTransferNode) == 8, "sizeof NRadEngine::NRadGame::CR14BatteryTransferNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14BatteryTransferNodeData::SR14BatteryTransferNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), transferrate(1.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
