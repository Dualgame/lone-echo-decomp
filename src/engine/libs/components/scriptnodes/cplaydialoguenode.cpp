#include "engine/libs/components/scriptnodes/cplaydialoguenode.h"
#include "engine/libs/components/cdialoguecs2.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CPlayDialogueNode::CPlayDialogueNode() : dcs(nullptr), dialoguestarted(0) {}

namespace NRadEngine {
void CPlayDialogueNode::Enter(const SPlayDialogueNodeData &data) {
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs && dcs->IsSceneCurrent(data.scenename)) {
        ComponentHandle(hdialogue, data.actor, data.component);
        if (hdialogue.Valid()) {
            CDialogue2CS::MT *dialoguecs = hdialogue.ComponentSystem<CDialogue2CS>();
            SCompactPoolHandle handle = hdialogue.Component();
            dialoguecs->DeferredPlayDialogue(handle, data.sound, data.text, Time());
        } else
            do {
                CFixedStringT<256> actorname_(data.actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CPlayDialogueNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
                } while (0);
            } while (0);
    }
}
}

namespace NRadEngine {
void CPlayDialogueNode::Exit(const SPlayDialogueNodeData &data) {
    if (dcs) {
        dcs->DeferredCheckNextScene();
        if (hdialogue.Valid()) {
            CDialogue2CS::MT *dialoguecs = hdialogue.ComponentSystem<CDialogue2CS>();
            dialoguecs->DeferredStopDialogue(hdialogue.Component(), data.sound);
        }
    }
}
}

namespace NRadEngine {
__int64 CPlayDialogueNode::Update(const SPlayDialogueNodeData &data) {
    CDialogue2CS::MT *dialoguecs = hdialogue.ComponentSystem<CDialogue2CS>();
    SCompactPoolHandle handle = hdialogue.Component();
    if (dcs && dcs->IsSceneCurrent(data.scenename) && hdialogue.Valid()) {
        if (!dialoguestarted && !dialoguecs->IsPlaying(handle, data.sound)) {
            return -1;
        } else if (!dialoguestarted && dialoguecs->IsPlaying(handle, data.sound)) {
            dialoguestarted = 1;
            return -1;
        } else if (dialoguecs->IsPlaying(handle, data.sound)) {
            return -1;
        }
    } else if (dcs && !dcs->IsSceneCurrent(data.scenename)) {
        if (dialoguecs && hdialogue.Valid())
            dialoguecs->DeferredStopDialogue(handle, data.sound);
        return 1;
    }
    return 0;
}
}
