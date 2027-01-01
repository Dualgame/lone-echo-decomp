#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetResetPlayerDataNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetResetPlayerDataNodeData {
public:
    SR14NetResetPlayerDataNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetResetPlayerDataNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetResetPlayerDataNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetResetPlayerDataNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetResetPlayerDataNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetResetPlayerDataNodeData::SR14NetResetPlayerDataNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetResetPlayerDataNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
