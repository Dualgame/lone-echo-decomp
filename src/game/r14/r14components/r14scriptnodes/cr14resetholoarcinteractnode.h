#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetHoloArcInteractNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetHoloArcInteractNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14ResetHoloArcInteractNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14ResetHoloArcInteractNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetHoloArcInteractNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetHoloArcInteractNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetHoloArcInteractNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetHoloArcInteractNodeData::SR14ResetHoloArcInteractNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ResetHoloArcInteractNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
