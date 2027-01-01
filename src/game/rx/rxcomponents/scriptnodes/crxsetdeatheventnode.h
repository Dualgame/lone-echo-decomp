#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxSetDeathEventNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxSetDeathEventNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 health;
    ::NRadEngine::CSymbol64 deathevent;
    SRxSetDeathEventNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(health);
        RAD_INSPECT(deathevent);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxSetDeathEventNodeData) == 24, "sizeof NRadEngine::NRadGame::SRxSetDeathEventNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetDeathEventNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxSetDeathEventNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetDeathEventNodeData, health) == 8, "offsetof NRadEngine::NRadGame::SRxSetDeathEventNodeData::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetDeathEventNodeData, deathevent) == 16, "offsetof NRadEngine::NRadGame::SRxSetDeathEventNodeData::deathevent");
namespace NRadEngine { namespace NRadGame {
class CRxSetDeathEventNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxSetDeathEventNode();
    void Enter(const ::NRadEngine::NRadGame::SRxSetDeathEventNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxSetDeathEventNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxSetDeathEventNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxSetDeathEventNode) == 8, "sizeof NRadEngine::NRadGame::CRxSetDeathEventNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SRxSetDeathEventNodeData::SRxSetDeathEventNodeData() { actor = health = deathevent = ::NRadEngine::kEmptySymbol; }

inline NRadEngine::NRadGame::CRxSetDeathEventNode::CRxSetDeathEventNode() : ::NRadEngine::CComponentScriptNode() {}
