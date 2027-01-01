#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14UpdateObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14UpdateObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int completeexpression;
    ::NRadEngine::SPad<4> pad_;
    SR14UpdateObjectiveNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(completeexpression);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14UpdateObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14UpdateObjectiveNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData, completeexpression) == 8, "offsetof NRadEngine::NRadGame::SR14UpdateObjectiveNodeData::completeexpression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14UpdateObjectiveNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14UpdateObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14UpdateObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14UpdateObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14UpdateObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14UpdateObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14UpdateObjectiveNodeData::SR14UpdateObjectiveNodeData() : objectivename(::NRadEngine::kEmptySymbol), completeexpression(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
