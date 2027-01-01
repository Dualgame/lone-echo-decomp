#include "engine/libs/components/scriptnodes/cdialoguesceneforcecompletenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDialogueSceneForceCompleteNode::CDialogueSceneForceCompleteNode() {}

namespace NRadEngine {
void CDialogueSceneForceCompleteNode::Enter(const SDialogueSceneForceCompleteNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredForceFinishScene(data.scenename);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to force dialogue scene '%s' to complete", data.scenename.String());
        } while (0);
}
}

void NRadEngine::CDialogueSceneForceCompleteNode::Exit(const ::NRadEngine::SDialogueSceneForceCompleteNodeData &) {}
unsigned int NRadEngine::CDialogueSceneForceCompleteNode::Update(const ::NRadEngine::SDialogueSceneForceCompleteNodeData &) { return 0; }
