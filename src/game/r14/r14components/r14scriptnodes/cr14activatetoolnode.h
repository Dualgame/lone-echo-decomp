#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ActivateToolNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ActivateToolNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned __int64 tool;
    ::NRadEngine::CSymbol64 state;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14ActivateToolNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(tool);
        RAD_INSPECT(state);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ActivateToolNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14ActivateToolNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, tool) == 16, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::tool");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, state) == 24, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, enable) == 32, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ActivateToolNodeData, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14ActivateToolNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ActivateToolNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ActivateToolNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ActivateToolNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ActivateToolNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ActivateToolNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActivateToolNode) == 8, "sizeof NRadEngine::NRadGame::CR14ActivateToolNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ActivateToolNodeData::SR14ActivateToolNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; tool = 0xffffffffffffffffULL; state = ::NRadEngine::kEmptySymbol; enable = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14ActivateToolNode::CR14ActivateToolNode() {}
