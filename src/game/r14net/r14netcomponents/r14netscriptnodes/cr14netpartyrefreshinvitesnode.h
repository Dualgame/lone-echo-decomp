#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyRefreshInvitesNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyRefreshInvitesNodeData {
public:
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyRefreshInvitesNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetPartyRefreshInvitesNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyRefreshInvitesNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitesNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitesNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitesNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyRefreshInvitesNode) == 24, "sizeof NRadEngine::NRadGame::CR14NetPartyRefreshInvitesNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyRefreshInvitesNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14NetPartyRefreshInvitesNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartyRefreshInvitesNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
