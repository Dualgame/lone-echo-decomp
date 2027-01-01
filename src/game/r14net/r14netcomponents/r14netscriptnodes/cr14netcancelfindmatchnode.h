#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetCancelFindMatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetCancelFindMatchNodeData {
public:
    SR14NetCancelFindMatchNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetCancelFindMatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetCancelFindMatchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetCancelFindMatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetCancelFindMatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetCancelFindMatchNodeData::SR14NetCancelFindMatchNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetCancelFindMatchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

inline NRadEngine::NRadGame::CR14NetCancelFindMatchNode::CR14NetCancelFindMatchNode() {}
