#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetApplyItemNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetApplyItemNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 item;
    ::NRadEngine::CSymbol64 itemslot;
    SR14NetApplyItemNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(item);
        RAD_INSPECT(itemslot);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetApplyItemNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14NetApplyItemNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyItemNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14NetApplyItemNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyItemNodeData, item) == 8, "offsetof NRadEngine::NRadGame::SR14NetApplyItemNodeData::item");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyItemNodeData, itemslot) == 16, "offsetof NRadEngine::NRadGame::SR14NetApplyItemNodeData::itemslot");
namespace NRadEngine { namespace NRadGame {
class CR14NetApplyItemNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetApplyItemNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetApplyItemNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetApplyItemNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetApplyItemNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetApplyItemNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetApplyItemNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetApplyItemNodeData::SR14NetApplyItemNodeData() : actor(::NRadEngine::kEmptySymbol), item(::NRadEngine::kEmptySymbol), itemslot(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14NetApplyItemNode::CR14NetApplyItemNode() {}
