#pragma once

#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSceneNodeData; }
namespace NRadEngine {
struct SDialogueSceneNodeData {
public:
    ::NRadEngine::CSymbol64 scenename;
    ::NRadEngine::CSymbol64 scenetype;
    unsigned int channel;
    ::NRadEngine::SPad<4> pad_;
    SDialogueSceneNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(scenename);
        RAD_INSPECT(scenetype);
        RAD_INSPECT(channel);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneNodeData) == 24, "sizeof NRadEngine::SDialogueSceneNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSceneNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueSceneNodeData::scenename");
static_assert(offsetof(::NRadEngine::SDialogueSceneNodeData, scenetype) == 8, "offsetof NRadEngine::SDialogueSceneNodeData::scenetype");
static_assert(offsetof(::NRadEngine::SDialogueSceneNodeData, channel) == 16, "offsetof NRadEngine::SDialogueSceneNodeData::channel");
static_assert(offsetof(::NRadEngine::SDialogueSceneNodeData, pad_) == 20, "offsetof NRadEngine::SDialogueSceneNodeData::pad_");
namespace NRadEngine {
class CDialogueSceneNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    ::NRadEngine::CDialogueSceneCS::MT * dcs;
    CDialogueSceneNode();
    void Enter(const ::NRadEngine::SDialogueSceneNodeData &);
    void Exit(const ::NRadEngine::SDialogueSceneNodeData &);
    __int64 Update(const ::NRadEngine::SDialogueSceneNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneNode) == 32, "sizeof NRadEngine::CDialogueSceneNode");
static_assert(offsetof(::NRadEngine::CDialogueSceneNode, marker) == 8, "offsetof NRadEngine::CDialogueSceneNode::marker");
static_assert(offsetof(::NRadEngine::CDialogueSceneNode, dcs) == 24, "offsetof NRadEngine::CDialogueSceneNode::dcs");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SDialogueSceneNodeData::SDialogueSceneNodeData() {
    scenename = ::NRadEngine::kEmptySymbol;
    scenetype = RAD_SYM("Normal");
    channel = 0;
}
