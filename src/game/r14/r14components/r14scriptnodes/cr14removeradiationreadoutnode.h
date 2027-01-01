#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RemoveRadiationReadoutNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RemoveRadiationReadoutNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    SR14RemoveRadiationReadoutNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData::actor");
namespace NRadEngine { namespace NRadGame {
class CR14RemoveRadiationReadoutNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RemoveRadiationReadoutNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemoveRadiationReadoutNode) == 8, "sizeof NRadEngine::NRadGame::CR14RemoveRadiationReadoutNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RemoveRadiationReadoutNodeData::SR14RemoveRadiationReadoutNodeData() : actor(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RemoveRadiationReadoutNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
