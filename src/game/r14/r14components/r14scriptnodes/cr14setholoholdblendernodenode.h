#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetHoloHoldBlenderNodeNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetHoloHoldBlenderNodeNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float val;
    ::NRadEngine::SPad<4> pad_;
    SR14SetHoloHoldBlenderNodeNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData, val) == 16, "offsetof NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData::val");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SetHoloHoldBlenderNodeNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetHoloHoldBlenderNodeNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetHoloHoldBlenderNodeNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetHoloHoldBlenderNodeNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetHoloHoldBlenderNodeNodeData::SR14SetHoloHoldBlenderNodeNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; val = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetHoloHoldBlenderNodeNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(val);
    RAD_INSPECT(pad_);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14SetHoloHoldBlenderNodeNode::CR14SetHoloHoldBlenderNodeNode() {}
