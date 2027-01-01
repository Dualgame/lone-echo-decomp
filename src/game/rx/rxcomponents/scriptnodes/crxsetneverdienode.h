#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxSetNeverDieNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxSetNeverDieNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 health;
    unsigned int neverdie;
    ::NRadEngine::SPad<4> pad_;
    SRxSetNeverDieNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(health);
        RAD_INSPECT(neverdie);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxSetNeverDieNodeData) == 24, "sizeof NRadEngine::NRadGame::SRxSetNeverDieNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetNeverDieNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxSetNeverDieNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetNeverDieNodeData, health) == 8, "offsetof NRadEngine::NRadGame::SRxSetNeverDieNodeData::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetNeverDieNodeData, neverdie) == 16, "offsetof NRadEngine::NRadGame::SRxSetNeverDieNodeData::neverdie");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetNeverDieNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SRxSetNeverDieNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CRxSetNeverDieNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxSetNeverDieNode();
    void Enter(const ::NRadEngine::NRadGame::SRxSetNeverDieNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxSetNeverDieNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxSetNeverDieNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxSetNeverDieNode) == 8, "sizeof NRadEngine::NRadGame::CRxSetNeverDieNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SRxSetNeverDieNodeData::SRxSetNeverDieNodeData() { actor = health = ::NRadEngine::kEmptySymbol; neverdie = 1; }

inline NRadEngine::NRadGame::CRxSetNeverDieNode::CRxSetNeverDieNode() : ::NRadEngine::CComponentScriptNode() {}
