#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SyncLevelLoadsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SyncLevelLoadsNodeData {
public:
    unsigned int waitoninactivegamespaces;
    ::NRadEngine::SPad<4> pad_;
    SR14SyncLevelLoadsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData, waitoninactivegamespaces) == 0, "offsetof NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData::waitoninactivegamespaces");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SyncLevelLoadsNode : public ::NRadEngine::CComponentScriptNode {
public:
    unsigned int waitoninactivegamespaces;
    unsigned int ranupdateexclusive;
    CR14SyncLevelLoadsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData &);
    void UpdateExclusive();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SyncLevelLoadsNode) == 16, "sizeof NRadEngine::NRadGame::CR14SyncLevelLoadsNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncLevelLoadsNode, waitoninactivegamespaces) == 8, "offsetof NRadEngine::NRadGame::CR14SyncLevelLoadsNode::waitoninactivegamespaces");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncLevelLoadsNode, ranupdateexclusive) == 12, "offsetof NRadEngine::NRadGame::CR14SyncLevelLoadsNode::ranupdateexclusive");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SyncLevelLoadsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(waitoninactivegamespaces);
    RAD_INSPECT(pad_);
    return 0;
}
}}

inline NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData::SR14SyncLevelLoadsNodeData() { waitoninactivegamespaces = 0; }
