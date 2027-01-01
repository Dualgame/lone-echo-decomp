#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayEmoteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayEmoteNodeData {
public:
    ::NRadEngine::CSymbol64 emoteslot;
    SR14NetPlayEmoteNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14NetPlayEmoteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData, emoteslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayEmoteNodeData::emoteslot");
namespace NRadEngine { namespace NRadGame {
class CR14NetPlayEmoteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetPlayEmoteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayEmoteNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPlayEmoteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetPlayEmoteNodeData::SR14NetPlayEmoteNodeData() : emoteslot(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPlayEmoteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(emoteslot);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetPlayEmoteNode::CR14NetPlayEmoteNode() {}
