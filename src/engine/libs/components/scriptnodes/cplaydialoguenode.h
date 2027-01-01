#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CDialogue2CS; }
namespace NRadEngine { struct SPlayDialogueNodeData; }
namespace NRadEngine {
struct SPlayDialogueNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 scenename;
    const char * text;
    ::NRadEngine::CSoundSymbol sound;
    unsigned int channel;
    SPlayDialogueNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(scenename);
        RAD_INSPECT(text);
        RAD_INSPECT(sound);
        RAD_INSPECT(channel);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SPlayDialogueNodeData) == 40, "sizeof NRadEngine::SPlayDialogueNodeData");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, actor) == 0, "offsetof NRadEngine::SPlayDialogueNodeData::actor");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, component) == 8, "offsetof NRadEngine::SPlayDialogueNodeData::component");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, scenename) == 16, "offsetof NRadEngine::SPlayDialogueNodeData::scenename");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, text) == 24, "offsetof NRadEngine::SPlayDialogueNodeData::text");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, sound) == 32, "offsetof NRadEngine::SPlayDialogueNodeData::sound");
static_assert(offsetof(::NRadEngine::SPlayDialogueNodeData, channel) == 36, "offsetof NRadEngine::SPlayDialogueNodeData::channel");
namespace NRadEngine {
class CPlayDialogueNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CDialogue2CS> hdialogue;
    ::NRadEngine::CDialogueSceneCS::MT * dcs;
    unsigned int dialoguestarted;
    ::NRadEngine::SPad<4> pad_;
    CPlayDialogueNode();
    void Enter(const ::NRadEngine::SPlayDialogueNodeData &);
    void Exit(const ::NRadEngine::SPlayDialogueNodeData &);
    __int64 Update(const ::NRadEngine::SPlayDialogueNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPlayDialogueNode) == 72, "sizeof NRadEngine::CPlayDialogueNode");
static_assert(offsetof(::NRadEngine::CPlayDialogueNode, hdialogue) == 8, "offsetof NRadEngine::CPlayDialogueNode::hdialogue");
static_assert(offsetof(::NRadEngine::CPlayDialogueNode, dcs) == 56, "offsetof NRadEngine::CPlayDialogueNode::dcs");
static_assert(offsetof(::NRadEngine::CPlayDialogueNode, dialoguestarted) == 64, "offsetof NRadEngine::CPlayDialogueNode::dialoguestarted");
static_assert(offsetof(::NRadEngine::CPlayDialogueNode, pad_) == 68, "offsetof NRadEngine::CPlayDialogueNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SPlayDialogueNodeData::SPlayDialogueNodeData() {
    actor = ::NRadEngine::kEmptySymbol;
    component = ::NRadEngine::kEmptySymbol;
    text = "";
    sound = ::NRadEngine::CSoundSymbol();
    channel = 0;
}
