#include "engine/libs/components/scriptnodes/cdialoguesceneclearcompletenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDialogueSceneClearCompleteNode::CDialogueSceneClearCompleteNode() {}

namespace NRadEngine {
void CDialogueSceneClearCompleteNode::Enter(const SDialogueSceneClearCompleteNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredClearFinishScene(data.scenename);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to force dialogue scene '%s' to active", data.scenename.String());
        } while (0);
}
}

void NRadEngine::CDialogueSceneClearCompleteNode::Exit(const ::NRadEngine::SDialogueSceneClearCompleteNodeData &) {}
unsigned int NRadEngine::CDialogueSceneClearCompleteNode::Update(const ::NRadEngine::SDialogueSceneClearCompleteNodeData &) { return 0; }
