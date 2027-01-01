#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetResetGameNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetResetGameNodeData {
public:
    SR14NetResetGameNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetResetGameNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetResetGameNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetResetGameNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetResetGameNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetResetGameNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetResetGameNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetResetGameNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetResetGameNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetResetGameNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetResetGameNodeData::SR14NetResetGameNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetResetGameNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
