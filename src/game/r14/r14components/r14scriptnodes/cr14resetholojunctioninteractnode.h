#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetHoloJunctionInteractNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetHoloJunctionInteractNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14ResetHoloJunctionInteractNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14ResetHoloJunctionInteractNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetHoloJunctionInteractNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetHoloJunctionInteractNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetHoloJunctionInteractNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetHoloJunctionInteractNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetHoloJunctionInteractNodeData::SR14ResetHoloJunctionInteractNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ResetHoloJunctionInteractNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}

inline NRadEngine::NRadGame::CR14ResetHoloJunctionInteractNode::CR14ResetHoloJunctionInteractNode() {}
