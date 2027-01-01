#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetMultiplayerLoadoutNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetMultiplayerLoadoutNodeData {
public:
    ::NRadEngine::CSymbol64 loadout;
    SR14SetMultiplayerLoadoutNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData, loadout) == 0, "offsetof NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData::loadout");
namespace NRadEngine { namespace NRadGame {
class CR14SetMultiplayerLoadoutNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetMultiplayerLoadoutNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetMultiplayerLoadoutNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetMultiplayerLoadoutNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetMultiplayerLoadoutNodeData::SR14SetMultiplayerLoadoutNodeData() : loadout(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetMultiplayerLoadoutNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(loadout);
    return 0;
}
}}
