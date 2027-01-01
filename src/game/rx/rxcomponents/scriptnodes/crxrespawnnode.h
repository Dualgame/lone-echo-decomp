#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxRespawnNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SRxRespawnNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    SRxRespawnNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnNodeData) == 16, "sizeof NRadEngine::NRadGame::SRxRespawnNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SRxRespawnNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnNodeData, component) == 8, "offsetof NRadEngine::NRadGame::SRxRespawnNodeData::component");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRxRespawnNode();
    void Enter(const ::NRadEngine::NRadGame::SRxRespawnNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SRxRespawnNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SRxRespawnNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnNode) == 8, "sizeof NRadEngine::NRadGame::CRxRespawnNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SRxRespawnNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}

inline NRadEngine::NRadGame::SRxRespawnNodeData::SRxRespawnNodeData() { actor = component = ::NRadEngine::kEmptySymbol; }

inline NRadEngine::NRadGame::CRxRespawnNode::CRxRespawnNode() : ::NRadEngine::CComponentScriptNode() {}
