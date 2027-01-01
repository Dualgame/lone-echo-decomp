#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetEquipItemNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetEquipItemNodeData {
public:
    ::NRadEngine::CSymbol64 itemslot;
    ::NRadEngine::CSymbol64 itemname;
    ::NRadEngine::CSymbol64 instanceid;
    SR14NetEquipItemNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(itemslot);
        RAD_INSPECT(itemname);
        RAD_INSPECT(instanceid);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetEquipItemNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14NetEquipItemNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipItemNodeData, itemslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetEquipItemNodeData::itemslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipItemNodeData, itemname) == 8, "offsetof NRadEngine::NRadGame::SR14NetEquipItemNodeData::itemname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipItemNodeData, instanceid) == 16, "offsetof NRadEngine::NRadGame::SR14NetEquipItemNodeData::instanceid");
namespace NRadEngine { namespace NRadGame {
class CR14NetEquipItemNode : public ::NRadEngine::CComponentScriptNode {
public:
    unsigned int equipped;
    ::NRadEngine::SPad<4> pad_;
    CR14NetEquipItemNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetEquipItemNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetEquipItemNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetEquipItemNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetEquipItemNode) == 16, "sizeof NRadEngine::NRadGame::CR14NetEquipItemNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetEquipItemNode, equipped) == 8, "offsetof NRadEngine::NRadGame::CR14NetEquipItemNode::equipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetEquipItemNode, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14NetEquipItemNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetEquipItemNodeData::SR14NetEquipItemNodeData() : itemslot(::NRadEngine::kEmptySymbol), itemname(::NRadEngine::kEmptySymbol), instanceid(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetEquipItemNode::CR14NetEquipItemNode() : equipped(0) {}
