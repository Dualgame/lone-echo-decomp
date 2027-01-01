#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ForceHoldReleaseNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ForceHoldReleaseNodeData {
public:
    unsigned __int64 hand;
    SR14ForceHoldReleaseNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData, hand) == 0, "offsetof NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData::hand");
namespace NRadEngine { namespace NRadGame {
class CR14ForceHoldReleaseNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ForceHoldReleaseNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ForceHoldReleaseNode) == 8, "sizeof NRadEngine::NRadGame::CR14ForceHoldReleaseNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ForceHoldReleaseNodeData::SR14ForceHoldReleaseNodeData() : hand(2) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ForceHoldReleaseNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(hand);
    return 0;
}
}}
