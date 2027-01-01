#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetJoinFoundMatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetJoinFoundMatchNodeData {
public:
    SR14NetJoinFoundMatchNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetJoinFoundMatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetJoinFoundMatchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetJoinFoundMatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetJoinFoundMatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetJoinFoundMatchNodeData::SR14NetJoinFoundMatchNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetJoinFoundMatchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetJoinFoundMatchNode::CR14NetJoinFoundMatchNode() {}
