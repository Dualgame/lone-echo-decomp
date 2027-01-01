#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SStopAllDialogueNodeData; }
namespace NRadEngine {
struct SStopAllDialogueNodeData {
public:
    unsigned int channel;
    ::NRadEngine::SPad<4> pad_;
    SStopAllDialogueNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SStopAllDialogueNodeData) == 8, "sizeof NRadEngine::SStopAllDialogueNodeData");
static_assert(offsetof(::NRadEngine::SStopAllDialogueNodeData, channel) == 0, "offsetof NRadEngine::SStopAllDialogueNodeData::channel");
static_assert(offsetof(::NRadEngine::SStopAllDialogueNodeData, pad_) == 4, "offsetof NRadEngine::SStopAllDialogueNodeData::pad_");
namespace NRadEngine {
class CStopAllDialogueNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CStopAllDialogueNode();
    void Enter(const ::NRadEngine::SStopAllDialogueNodeData &);
    void Exit(const ::NRadEngine::SStopAllDialogueNodeData &);
    __int64 Update(const ::NRadEngine::SStopAllDialogueNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CStopAllDialogueNode) == 24, "sizeof NRadEngine::CStopAllDialogueNode");
static_assert(offsetof(::NRadEngine::CStopAllDialogueNode, marker) == 8, "offsetof NRadEngine::CStopAllDialogueNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SStopAllDialogueNodeData::SStopAllDialogueNodeData() : channel(0) {}
}
namespace NRadEngine {
template <class I> int SStopAllDialogueNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
