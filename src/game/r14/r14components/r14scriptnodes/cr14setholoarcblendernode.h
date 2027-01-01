#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetHoloArcBlenderNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetHoloArcBlenderNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float val;
    ::NRadEngine::SPad<4> pad_;
    SR14SetHoloArcBlenderNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(val);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData, val) == 16, "offsetof NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData::val");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SetHoloArcBlenderNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetHoloArcBlenderNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetHoloArcBlenderNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetHoloArcBlenderNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetHoloArcBlenderNodeData::SR14SetHoloArcBlenderNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; val = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14SetHoloArcBlenderNode::CR14SetHoloArcBlenderNode() {}
