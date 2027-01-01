#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14MoveLinearConstraintTouchInteractNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14MoveLinearConstraintTouchInteractNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned __int64 type;
    float alongaxis;
    ::NRadEngine::C3Vector position;
    unsigned int warp;
    ::NRadEngine::SPad<4> pad_;
    SR14MoveLinearConstraintTouchInteractNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(type);
        RAD_INSPECT(alongaxis);
        RAD_INSPECT_AS(position.x, "X");
        RAD_INSPECT_AS(position.y, "Y");
        RAD_INSPECT_AS(position.z, "Z");
        RAD_INSPECT(warp);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData) == 48, "sizeof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, type) == 16, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, alongaxis) == 24, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::alongaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, position) == 28, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::position");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, warp) == 40, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::warp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData, pad_) == 44, "offsetof NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14MoveLinearConstraintTouchInteractNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14MoveLinearConstraintTouchInteractNode();
    void Enter(const ::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MoveLinearConstraintTouchInteractNode) == 8, "sizeof NRadEngine::NRadGame::CR14MoveLinearConstraintTouchInteractNode");

namespace NRadEngine { namespace NRadGame {
inline SR14MoveLinearConstraintTouchInteractNodeData::SR14MoveLinearConstraintTouchInteractNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; type = 0; alongaxis = 0.0f; warp = 1; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
