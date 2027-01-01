#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetHoloRingsInteractNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetHoloRingsInteractNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14ResetHoloRingsInteractNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14ResetHoloRingsInteractNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetHoloRingsInteractNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetHoloRingsInteractNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetHoloRingsInteractNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetHoloRingsInteractNodeData::SR14ResetHoloRingsInteractNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ResetHoloRingsInteractNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
