#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14UpdateCinObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14UpdateCinObjectiveNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int playexpression;
    ::NRadEngine::SPad<4> pad_;
    SR14UpdateCinObjectiveNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(playexpression);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData, playexpression) == 8, "offsetof NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData::playexpression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14UpdateCinObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14UpdateCinObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14UpdateCinObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14UpdateCinObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14UpdateCinObjectiveNodeData::SR14UpdateCinObjectiveNodeData() : objectivename(::NRadEngine::kEmptySymbol), playexpression(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
