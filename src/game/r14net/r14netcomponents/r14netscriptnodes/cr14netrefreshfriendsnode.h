#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetRefreshFriendsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetRefreshFriendsNodeData {
public:
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRefreshFriendsNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetRefreshFriendsNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetRefreshFriendsNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    void Enter(const ::NRadEngine::NRadGame::SR14NetRefreshFriendsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetRefreshFriendsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetRefreshFriendsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRefreshFriendsNode) == 24, "sizeof NRadEngine::NRadGame::CR14NetRefreshFriendsNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetRefreshFriendsNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14NetRefreshFriendsNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetRefreshFriendsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
