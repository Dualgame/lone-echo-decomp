#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetHandGestureOverrideContextNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetHandGestureOverrideContextNodeData {
public:
    unsigned __int64 context;
    SR14SetHandGestureOverrideContextNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData, context) == 0, "offsetof NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData::context");
namespace NRadEngine { namespace NRadGame {
class CR14SetHandGestureOverrideContextNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetHandGestureOverrideContextNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetHandGestureOverrideContextNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetHandGestureOverrideContextNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetHandGestureOverrideContextNodeData::SR14SetHandGestureOverrideContextNodeData() : context(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetHandGestureOverrideContextNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(context);
    return 0;
}
}}
