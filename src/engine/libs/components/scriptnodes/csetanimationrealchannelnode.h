#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { struct SSetAnimationRealChannelNodeData; }
namespace NRadEngine {
struct SSetAnimationRealChannelNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 channelid;
    unsigned int type;
    float value;
    float blend;
    float duration;
    unsigned int persistent;
    ::NRadEngine::SPad<4> _pad0;
    SSetAnimationRealChannelNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(channelid);
        RAD_INSPECT(type);
        RAD_INSPECT(value);
        RAD_INSPECT(blend);
        RAD_INSPECT(duration);
        RAD_INSPECT(persistent);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetAnimationRealChannelNodeData) == 48, "sizeof NRadEngine::SSetAnimationRealChannelNodeData");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, actor) == 0, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, component) == 8, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::component");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, channelid) == 16, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::channelid");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, type) == 24, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::type");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, value) == 28, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::value");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, blend) == 32, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::blend");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, duration) == 36, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::duration");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, persistent) == 40, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::persistent");
static_assert(offsetof(::NRadEngine::SSetAnimationRealChannelNodeData, _pad0) == 44, "offsetof NRadEngine::SSetAnimationRealChannelNodeData::_pad0");
namespace NRadEngine {
class CSetAnimationRealChannelNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> hanim;
    unsigned __int64 channel;
    CSetAnimationRealChannelNode();
    void Enter(const ::NRadEngine::SSetAnimationRealChannelNodeData &);
    void Exit(const ::NRadEngine::SSetAnimationRealChannelNodeData &);
    unsigned int Update(const ::NRadEngine::SSetAnimationRealChannelNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetAnimationRealChannelNode) == 64, "sizeof NRadEngine::CSetAnimationRealChannelNode");
static_assert(offsetof(::NRadEngine::CSetAnimationRealChannelNode, hanim) == 8, "offsetof NRadEngine::CSetAnimationRealChannelNode::hanim");
static_assert(offsetof(::NRadEngine::CSetAnimationRealChannelNode, channel) == 56, "offsetof NRadEngine::CSetAnimationRealChannelNode::channel");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SSetAnimationRealChannelNodeData::SSetAnimationRealChannelNodeData() { type = 0; value = 0.0f; blend = 0.0f; duration = 0.0f; persistent = 0; }
