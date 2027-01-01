#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetApplyLoadoutToActorNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetApplyLoadoutToActorNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 loadout;
    SR14NetApplyLoadoutToActorNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(loadout);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData, loadout) == 8, "offsetof NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData::loadout");
namespace NRadEngine { namespace NRadGame {
class CR14NetApplyLoadoutToActorNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetApplyLoadoutToActorNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetApplyLoadoutToActorNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetApplyLoadoutToActorNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetApplyLoadoutToActorNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetApplyLoadoutToActorNodeData::SR14NetApplyLoadoutToActorNodeData() : actor(::NRadEngine::kEmptySymbol), loadout(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14NetApplyLoadoutToActorNode::CR14NetApplyLoadoutToActorNode() {}
