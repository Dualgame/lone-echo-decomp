#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyRespondToInviteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyRespondToInviteNodeData {
public:
    unsigned int index = 0xffffffff;
    unsigned int accept = 1;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(index);
        RAD_INSPECT(accept);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData, index) == 0, "offsetof NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData::index");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData, accept) == 4, "offsetof NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData::accept");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyRespondToInviteNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyRespondToInviteNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartyRespondToInviteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
