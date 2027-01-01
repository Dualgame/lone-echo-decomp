#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartySendInviteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartySendInviteNodeData {
public:
    unsigned int index = 0xffffffff;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14NetPartySendInviteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData, index) == 0, "offsetof NRadEngine::NRadGame::SR14NetPartySendInviteNodeData::index");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartySendInviteNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartySendInviteNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartySendInviteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartySendInviteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
