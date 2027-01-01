#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetToolActiveArmNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetToolActiveArmNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned __int64 arm;
    SR14SetToolActiveArmNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(arm);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14SetToolActiveArmNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetToolActiveArmNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetToolActiveArmNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData, arm) == 16, "offsetof NRadEngine::NRadGame::SR14SetToolActiveArmNodeData::arm");
namespace NRadEngine { namespace NRadGame {
class CR14SetToolActiveArmNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetToolActiveArmNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetToolActiveArmNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetToolActiveArmNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetToolActiveArmNodeData::SR14SetToolActiveArmNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; arm = 0xffffffffffffffffULL; }
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14SetToolActiveArmNode::CR14SetToolActiveArmNode() {}
