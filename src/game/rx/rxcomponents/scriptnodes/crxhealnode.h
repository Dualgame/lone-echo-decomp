#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxHealNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxHealNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 health;
    float amount;
    ::NRadEngine::SPad<4> pad_;
    SRxHealNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(health);
        RAD_INSPECT(amount);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxHealNodeData) == 24, "sizeof NRadEngine::NRadGame::SRxHealNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxHealNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealNodeData, health) == 8, "offsetof NRadEngine::NRadGame::SRxHealNodeData::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealNodeData, amount) == 16, "offsetof NRadEngine::NRadGame::SRxHealNodeData::amount");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SRxHealNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CRxHealNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxHealNode();
    void Enter(const ::NRadEngine::NRadGame::SRxHealNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxHealNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxHealNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxHealNode) == 8, "sizeof NRadEngine::NRadGame::CRxHealNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CRxHealNode::CRxHealNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::NRadGame::SRxHealNodeData::SRxHealNodeData() { actor = health = ::NRadEngine::kEmptySymbol; amount = 0.0f; }
