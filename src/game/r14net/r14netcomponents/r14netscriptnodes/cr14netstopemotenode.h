#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetStopEmoteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetStopEmoteNodeData {
public:
    SR14NetStopEmoteNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetStopEmoteNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetStopEmoteNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetStopEmoteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetStopEmoteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetStopEmoteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetStopEmoteNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetStopEmoteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetStopEmoteNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetStopEmoteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetStopEmoteNodeData::SR14NetStopEmoteNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetStopEmoteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetStopEmoteNode::CR14NetStopEmoteNode() {}
