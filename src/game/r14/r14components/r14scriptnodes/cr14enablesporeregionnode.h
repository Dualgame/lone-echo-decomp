#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableSporeRegionNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableSporeRegionNodeData {
public:
    ::NRadEngine::CSymbol64 volumename;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14EnableSporeRegionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(volumename);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14EnableSporeRegionNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData, volumename) == 0, "offsetof NRadEngine::NRadGame::SR14EnableSporeRegionNodeData::volumename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData, enable) == 8, "offsetof NRadEngine::NRadGame::SR14EnableSporeRegionNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14EnableSporeRegionNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14EnableSporeRegionNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::COBB volume;
    CR14EnableSporeRegionNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableSporeRegionNode) == 48, "sizeof NRadEngine::NRadGame::CR14EnableSporeRegionNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14EnableSporeRegionNode, volume) == 8, "offsetof NRadEngine::NRadGame::CR14EnableSporeRegionNode::volume");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableSporeRegionNodeData::SR14EnableSporeRegionNodeData() { volumename = ::NRadEngine::kEmptySymbol; enable = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
