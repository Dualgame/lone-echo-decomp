#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14PositionConstraintSetParentNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14PositionConstraintSetParentNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 parentactorname;
    ::NRadEngine::CSymbol64 parentcomponentname;
    SR14PositionConstraintSetParentNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(parentactorname);
        RAD_INSPECT(parentcomponentname);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData, parentactorname) == 16, "offsetof NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData::parentactorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData, parentcomponentname) == 24, "offsetof NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData::parentcomponentname");
namespace NRadEngine { namespace NRadGame {
class CR14PositionConstraintSetParentNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14PositionConstraintSetParentNode();
    void Enter(const ::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PositionConstraintSetParentNode) == 8, "sizeof NRadEngine::NRadGame::CR14PositionConstraintSetParentNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14PositionConstraintSetParentNodeData::SR14PositionConstraintSetParentNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; parentactorname = ::NRadEngine::kEmptySymbol; parentcomponentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
