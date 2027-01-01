#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RefreshSaveSlotsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RefreshSaveSlotsNodeData {
public:
    SR14RefreshSaveSlotsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14RefreshSaveSlotsNode : public ::NRadEngine::CComponentScriptNode {
public:
    unsigned int executed;
    ::NRadEngine::SPad<4> pad_;
    CR14RefreshSaveSlotsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData &);
    void UpdateExclusive();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsNode) == 16, "sizeof NRadEngine::NRadGame::CR14RefreshSaveSlotsNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsNode, executed) == 8, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsNode::executed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsNode, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RefreshSaveSlotsNodeData::SR14RefreshSaveSlotsNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RefreshSaveSlotsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
