#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14AddRemovePowerTargetNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14AddRemovePowerTargetNodeData {
public:
    ::NRadEngine::CSymbol64 sourceactor;
    ::NRadEngine::CSymbol64 sourcecomponent;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    unsigned __int64 group;
    unsigned int add;
    ::NRadEngine::SPad<4> pad_;
    SR14AddRemovePowerTargetNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(sourceactor);
        RAD_INSPECT(sourcecomponent);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targetcomponent);
        RAD_INSPECT(group);
        RAD_INSPECT(add);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData) == 48, "sizeof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, sourceactor) == 0, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::sourceactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, sourcecomponent) == 8, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::sourcecomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, targetactor) == 16, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, targetcomponent) == 24, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::targetcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, group) == 32, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::group");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, add) == 40, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::add");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData, pad_) == 44, "offsetof NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14AddRemovePowerTargetNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14AddRemovePowerTargetNode();
    void Enter(const ::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AddRemovePowerTargetNode) == 8, "sizeof NRadEngine::NRadGame::CR14AddRemovePowerTargetNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AddRemovePowerTargetNodeData::SR14AddRemovePowerTargetNodeData() { sourceactor = ::NRadEngine::kEmptySymbol; sourcecomponent = ::NRadEngine::kEmptySymbol; targetactor = ::NRadEngine::kEmptySymbol; targetcomponent = ::NRadEngine::kEmptySymbol; group = 0; add = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
