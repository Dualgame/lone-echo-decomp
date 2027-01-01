#include "engine/libs/components/scriptnodes/cdialoguescenenode.h"
#include "components/scriptnodes/cdialoguescenenode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CDialogueSceneNode::CDialogueSceneNode() : dcs(nullptr) {}

namespace NRadEngine {
void CDialogueSceneNode::Enter(const SDialogueSceneNodeData &data) {
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (!dcs) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "[DIALOGUE] Couldn't start scene because there is no dialogue system");
        } while (0);
    } else {
        SDialogueScene scene;
        scene.scenename = data.scenename;
        scene.levelname = GameSpaceMT(kEmptySymbol)->LevelName();
        scene.scenetype = data.scenetype;
        dcs->DeferredRequestScene(data.channel, scene);
        marker = dcs->DeferredMethodMarker();
    }
}
}

void NRadEngine::CDialogueSceneNode::Exit(const ::NRadEngine::SDialogueSceneNodeData &) {}

namespace NRadEngine {
__int64 NRadEngine::CDialogueSceneNode::Update(const NRadEngine::SDialogueSceneNodeData &data)
{
    if (!marker.queue || !marker.queue->CheckMarker(marker.counter))
        return -1;
    if (!dcs)
        return 1;
    if (!dcs->IsSceneActive(data.channel, data.scenename)) {
        do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eError, 0,
            "~ [DIALOGUE] Aborting dialogue scene, request is no longer active. ~\n"
            "\tScript:" "    " "    " "   " "%s\n"
            "\tNode UUID:" "    " "    " "%08llx\n"
            "\tScene:" "    " "    " "    " "%s\n"
            "\tType:" "    " "    " "    " " " "%s\n",
            context->script->name.String(), context->currentnode, data.scenename.String(), data.scenetype.String()); } while (0);
        return 1;
    }
    if (dcs->IsSceneCurrent(data.channel, data.scenename))
        return dcs->HasSceneFinished(data.scenename) ? 1 : 0;
    return -1;
}
}
