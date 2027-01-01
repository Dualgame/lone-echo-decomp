#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetFullScreenGradingNodeData; }
namespace NRadEngine {
struct SSetFullScreenGradingNodeData {
public:
    ::NRadEngine::C3Vector offsetlow;
    ::NRadEngine::C3Vector offsetmid;
    ::NRadEngine::C3Vector offsethigh;
    float offsetcenter;
    unsigned int restore;
    ::NRadEngine::SPad<4> pad_;
    SSetFullScreenGradingNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(offsetlow);
        RAD_INSPECT(offsetmid);
        RAD_INSPECT(offsethigh);
        RAD_INSPECT(offsetcenter);
        RAD_INSPECT(restore);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetFullScreenGradingNodeData) == 48, "sizeof NRadEngine::SSetFullScreenGradingNodeData");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, offsetlow) == 0, "offsetof NRadEngine::SSetFullScreenGradingNodeData::offsetlow");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, offsetmid) == 12, "offsetof NRadEngine::SSetFullScreenGradingNodeData::offsetmid");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, offsethigh) == 24, "offsetof NRadEngine::SSetFullScreenGradingNodeData::offsethigh");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, offsetcenter) == 36, "offsetof NRadEngine::SSetFullScreenGradingNodeData::offsetcenter");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, restore) == 40, "offsetof NRadEngine::SSetFullScreenGradingNodeData::restore");
static_assert(offsetof(::NRadEngine::SSetFullScreenGradingNodeData, pad_) == 44, "offsetof NRadEngine::SSetFullScreenGradingNodeData::pad_");
namespace NRadEngine {
class CSetFullScreenGradingNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::C3Vector prevoffsetlow;
    ::NRadEngine::C3Vector prevoffsetmid;
    ::NRadEngine::C3Vector prevoffsethigh;
    float prevoffsetcenter;
    CSetFullScreenGradingNode();
    void Enter(const ::NRadEngine::SSetFullScreenGradingNodeData &);
    void Exit(const ::NRadEngine::SSetFullScreenGradingNodeData &);
    __int64 Update(const ::NRadEngine::SSetFullScreenGradingNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetFullScreenGradingNode) == 48, "sizeof NRadEngine::CSetFullScreenGradingNode");
static_assert(offsetof(::NRadEngine::CSetFullScreenGradingNode, prevoffsetlow) == 8, "offsetof NRadEngine::CSetFullScreenGradingNode::prevoffsetlow");
static_assert(offsetof(::NRadEngine::CSetFullScreenGradingNode, prevoffsetmid) == 20, "offsetof NRadEngine::CSetFullScreenGradingNode::prevoffsetmid");
static_assert(offsetof(::NRadEngine::CSetFullScreenGradingNode, prevoffsethigh) == 32, "offsetof NRadEngine::CSetFullScreenGradingNode::prevoffsethigh");
static_assert(offsetof(::NRadEngine::CSetFullScreenGradingNode, prevoffsetcenter) == 44, "offsetof NRadEngine::CSetFullScreenGradingNode::prevoffsetcenter");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetFullScreenGradingNodeData::SSetFullScreenGradingNodeData() {}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetFullScreenGradingNode::CSetFullScreenGradingNode() : prevoffsetlow(0.0f), prevoffsetmid(0.0f), prevoffsethigh(0.0f) {}
