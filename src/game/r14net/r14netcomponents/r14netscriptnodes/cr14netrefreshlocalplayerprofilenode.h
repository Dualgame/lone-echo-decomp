#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetRefreshLocalPlayerProfileNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetRefreshLocalPlayerProfileNodeData {
public:
    SR14NetRefreshLocalPlayerProfileNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetRefreshLocalPlayerProfileNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetRefreshLocalPlayerProfileNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRefreshLocalPlayerProfileNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetRefreshLocalPlayerProfileNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetRefreshLocalPlayerProfileNodeData::SR14NetRefreshLocalPlayerProfileNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetRefreshLocalPlayerProfileNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetRefreshLocalPlayerProfileNode::CR14NetRefreshLocalPlayerProfileNode() {}
