#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetPartyLeaveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPartyLeaveNodeData {
public:
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetPartyLeaveNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyLeaveNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyLeaveNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartyLeaveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPartyLeaveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
