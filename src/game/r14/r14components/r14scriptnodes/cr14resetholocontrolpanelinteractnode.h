#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetHoloControlPanelInteractNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetHoloControlPanelInteractNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int fliptarget;
    ::NRadEngine::SPad<4> pad_;
    SR14ResetHoloControlPanelInteractNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(fliptarget);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData, fliptarget) == 16, "offsetof NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData::fliptarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ResetHoloControlPanelInteractNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetHoloControlPanelInteractNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetHoloControlPanelInteractNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetHoloControlPanelInteractNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetHoloControlPanelInteractNodeData::SR14ResetHoloControlPanelInteractNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; fliptarget = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
