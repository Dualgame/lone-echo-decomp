#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SStopAllDialogueInChannelNodeData; }
namespace NRadEngine {
struct SStopAllDialogueInChannelNodeData {
public:
    unsigned int channel;
    ::NRadEngine::SPad<4> pad_;
    SStopAllDialogueInChannelNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SStopAllDialogueInChannelNodeData) == 8, "sizeof NRadEngine::SStopAllDialogueInChannelNodeData");
static_assert(offsetof(::NRadEngine::SStopAllDialogueInChannelNodeData, channel) == 0, "offsetof NRadEngine::SStopAllDialogueInChannelNodeData::channel");
static_assert(offsetof(::NRadEngine::SStopAllDialogueInChannelNodeData, pad_) == 4, "offsetof NRadEngine::SStopAllDialogueInChannelNodeData::pad_");
namespace NRadEngine {
class CStopAllDialogueInChannelNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CStopAllDialogueInChannelNode();
    void Enter(const ::NRadEngine::SStopAllDialogueInChannelNodeData &);
    void Exit(const ::NRadEngine::SStopAllDialogueInChannelNodeData &);
    __int64 Update(const ::NRadEngine::SStopAllDialogueInChannelNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CStopAllDialogueInChannelNode) == 24, "sizeof NRadEngine::CStopAllDialogueInChannelNode");
static_assert(offsetof(::NRadEngine::CStopAllDialogueInChannelNode, marker) == 8, "offsetof NRadEngine::CStopAllDialogueInChannelNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SStopAllDialogueInChannelNodeData::SStopAllDialogueInChannelNodeData() : channel(0) {}
}
namespace NRadEngine {
template <class I> int SStopAllDialogueInChannelNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(channel);
    return 0;
}
}
