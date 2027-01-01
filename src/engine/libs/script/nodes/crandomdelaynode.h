#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SRandomDelayNodeData; }
namespace NRadEngine {
struct SRandomDelayNodeData {
public:
    ::NRadEngine::CRange time;
    SRandomDelayNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SRandomDelayNodeData) == 8, "sizeof NRadEngine::SRandomDelayNodeData");
static_assert(offsetof(::NRadEngine::SRandomDelayNodeData, time) == 0, "offsetof NRadEngine::SRandomDelayNodeData::time");
namespace NRadEngine {
class CRandomDelayNode : public ::NRadEngine::CScriptNode {
public:
    float time;
    ::NRadEngine::SPad<4> pad_;
    CRandomDelayNode();
    void Enter(const ::NRadEngine::SRandomDelayNodeData &);
    void Exit(const ::NRadEngine::SRandomDelayNodeData &);
    unsigned int Update(const ::NRadEngine::SRandomDelayNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CRandomDelayNode) == 16, "sizeof NRadEngine::CRandomDelayNode");
static_assert(offsetof(::NRadEngine::CRandomDelayNode, time) == 8, "offsetof NRadEngine::CRandomDelayNode::time");
static_assert(offsetof(::NRadEngine::CRandomDelayNode, pad_) == 12, "offsetof NRadEngine::CRandomDelayNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SRandomDelayNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(time);
    return 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CRandomDelayNode::CRandomDelayNode() : time(0.0f) {}
inline NRadEngine::SRandomDelayNodeData::SRandomDelayNodeData() {}
