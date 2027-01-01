#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyKickNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyKickNodeData {
public:
    unsigned int index = 0xffffffff;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyKickNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14NetPartyKickNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPartyKickNodeData, index) == 0, "offsetof NRadEngine::NRadGame::SR14NetPartyKickNodeData::index");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyKickNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyKickNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyKickNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyKickNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyKickNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartyKickNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartyKickNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
