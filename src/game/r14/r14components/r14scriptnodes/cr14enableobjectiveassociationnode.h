#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableObjectiveAssociationNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableObjectiveAssociationNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 objective;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14EnableObjectiveAssociationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(objective);
        RAD_INSPECT(enable);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData, objective) == 16, "offsetof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData::objective");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData, enable) == 24, "offsetof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14EnableObjectiveAssociationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableObjectiveAssociationNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableObjectiveAssociationNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableObjectiveAssociationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableObjectiveAssociationNodeData::SR14EnableObjectiveAssociationNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; objective = ::NRadEngine::kEmptySymbol; enable = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
