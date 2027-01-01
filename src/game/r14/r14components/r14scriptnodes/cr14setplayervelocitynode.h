#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetPlayerVelocityNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetPlayerVelocityNodeData {
public:
    ::NRadEngine::C3Vector velocity;
    SR14SetPlayerVelocityNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData) == 12, "sizeof NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData, velocity) == 0, "offsetof NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData::velocity");
namespace NRadEngine { namespace NRadGame {
class CR14SetPlayerVelocityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetPlayerVelocityNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetPlayerVelocityNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetPlayerVelocityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetPlayerVelocityNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(velocity);
    return 0;
}
}}

#include "engine/libs/numerics/c3vector.h"
inline NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData::SR14SetPlayerVelocityNodeData() { velocity = ::NRadEngine::C3Vector(0.0f); }
