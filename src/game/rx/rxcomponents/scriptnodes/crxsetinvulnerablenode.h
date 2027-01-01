#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxSetInvulnerableNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxSetInvulnerableNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 health;
    unsigned int invulnerable;
    ::NRadEngine::SPad<4> pad_;
    SRxSetInvulnerableNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(health);
        RAD_INSPECT(invulnerable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxSetInvulnerableNodeData) == 24, "sizeof NRadEngine::NRadGame::SRxSetInvulnerableNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetInvulnerableNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxSetInvulnerableNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetInvulnerableNodeData, health) == 8, "offsetof NRadEngine::NRadGame::SRxSetInvulnerableNodeData::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetInvulnerableNodeData, invulnerable) == 16, "offsetof NRadEngine::NRadGame::SRxSetInvulnerableNodeData::invulnerable");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetInvulnerableNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SRxSetInvulnerableNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CRxSetInvulnerableNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxSetInvulnerableNode();
    void Enter(const ::NRadEngine::NRadGame::SRxSetInvulnerableNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxSetInvulnerableNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxSetInvulnerableNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxSetInvulnerableNode) == 8, "sizeof NRadEngine::NRadGame::CRxSetInvulnerableNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SRxSetInvulnerableNodeData::SRxSetInvulnerableNodeData() { actor = health = ::NRadEngine::kEmptySymbol; invulnerable = 1; }

inline NRadEngine::NRadGame::CRxSetInvulnerableNode::CRxSetInvulnerableNode() : ::NRadEngine::CComponentScriptNode() {}
