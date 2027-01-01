#include "engine/libs/components/scriptnodes/cdialoguescenefinishnode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDialogueSceneFinishNode::CDialogueSceneFinishNode() {}

namespace NRadEngine {
void CDialogueSceneFinishNode::Enter(const SDialogueSceneFinishNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredFinishScene(data.scenename);
        marker = dcs->DeferredMethodMarker();
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to finish dialogue scene '%s'", data.scenename.String());
        } while (0);
}
}

void NRadEngine::CDialogueSceneFinishNode::Exit(const ::NRadEngine::SDialogueSceneFinishNodeData &) {}

namespace NRadEngine {
__int64 CDialogueSceneFinishNode::Update(const SDialogueSceneFinishNodeData &)
{
    if (marker.Ready())
        return 0;
    return -1;
}
}
