#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ForceCystStateNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ForceCystStateNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 state;
    unsigned int lock;
    ::NRadEngine::SPad<4> pad_;
    SR14ForceCystStateNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(state);
        RAD_INSPECT(lock);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14ForceCystStateNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ForceCystStateNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ForceCystStateNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData, state) == 16, "offsetof NRadEngine::NRadGame::SR14ForceCystStateNodeData::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData, lock) == 24, "offsetof NRadEngine::NRadGame::SR14ForceCystStateNodeData::lock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForceCystStateNodeData, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14ForceCystStateNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ForceCystStateNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ForceCystStateNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ForceCystStateNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ForceCystStateNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ForceCystStateNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ForceCystStateNode) == 8, "sizeof NRadEngine::NRadGame::CR14ForceCystStateNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ForceCystStateNodeData::SR14ForceCystStateNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), state(::NRadEngine::kEmptySymbol), lock(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
