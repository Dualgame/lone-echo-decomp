#include "engine/libs/components/scriptnodes/cstopalldialoguenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CStopAllDialogueNode::CStopAllDialogueNode() {}

namespace NRadEngine {
void CStopAllDialogueNode::Enter(const SStopAllDialogueNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredStopAllDialogue();
        marker = dcs->DeferredMethodMarker();
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "[DIALOGUE] Couldn't be stopped because there is no dialogue system");
        } while (0);
}
}

void NRadEngine::CStopAllDialogueNode::Exit(const ::NRadEngine::SStopAllDialogueNodeData &) {}

namespace NRadEngine {
__int64 CStopAllDialogueNode::Update(const SStopAllDialogueNodeData &)
{
    if (marker.Ready())
        return 0;
    return -1;
}
}
