#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RetireObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RetireObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int forcecomplete;
    ::NRadEngine::SPad<4> pad_;
    SR14RetireObjectiveNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(forcecomplete);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RetireObjectiveNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14RetireObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RetireObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14RetireObjectiveNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RetireObjectiveNodeData, forcecomplete) == 8, "offsetof NRadEngine::NRadGame::SR14RetireObjectiveNodeData::forcecomplete");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RetireObjectiveNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14RetireObjectiveNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14RetireObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RetireObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RetireObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RetireObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RetireObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RetireObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14RetireObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RetireObjectiveNodeData::SR14RetireObjectiveNodeData() { objectivename = ::NRadEngine::kEmptySymbol; forcecomplete = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
