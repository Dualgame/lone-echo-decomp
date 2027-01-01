#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxSetMinimumHealthNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxSetMinimumHealthNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 health;
    float minhealth;
    unsigned int enable;
    SRxSetMinimumHealthNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(health);
        RAD_INSPECT(minhealth);
        RAD_INSPECT(enable);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData) == 24, "sizeof NRadEngine::NRadGame::SRxSetMinimumHealthNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxSetMinimumHealthNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData, health) == 8, "offsetof NRadEngine::NRadGame::SRxSetMinimumHealthNodeData::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData, minhealth) == 16, "offsetof NRadEngine::NRadGame::SRxSetMinimumHealthNodeData::minhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData, enable) == 20, "offsetof NRadEngine::NRadGame::SRxSetMinimumHealthNodeData::enable");
namespace NRadEngine { namespace NRadGame {
class CRxSetMinimumHealthNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxSetMinimumHealthNode();
    void Enter(const ::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxSetMinimumHealthNode) == 8, "sizeof NRadEngine::NRadGame::CRxSetMinimumHealthNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CRxSetMinimumHealthNode::CRxSetMinimumHealthNode() : ::NRadEngine::CComponentScriptNode() {}
inline NRadEngine::NRadGame::SRxSetMinimumHealthNodeData::SRxSetMinimumHealthNodeData() { actor = health = ::NRadEngine::kEmptySymbol; minhealth = 0.0f; enable = 1; }
