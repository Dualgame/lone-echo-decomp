#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyRefreshInvitableUsersNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyRefreshInvitableUsersNodeData {
public:
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyRefreshInvitableUsersNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyRefreshInvitableUsersNode) == 24, "sizeof NRadEngine::NRadGame::CR14NetPartyRefreshInvitableUsersNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyRefreshInvitableUsersNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14NetPartyRefreshInvitableUsersNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartyRefreshInvitableUsersNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
