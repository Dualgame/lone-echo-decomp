#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyPassOwnershipNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyPassOwnershipNodeData {
public:
    unsigned int index = 0xffffffff;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData, index) == 0, "offsetof NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData::index");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyPassOwnershipNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyPassOwnershipNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyPassOwnershipNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartyPassOwnershipNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartyPassOwnershipNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
