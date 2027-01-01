#include "engine/libs/components/scriptnodes/cdialogueselectchoicenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDialogueSelectChoiceNode::CDialogueSelectChoiceNode() {}

namespace NRadEngine {
void CDialogueSelectChoiceNode::Enter(const SDialogueSelectChoiceNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs)
        dcs->DeferredSelectChoice(data.choice);
}
}

void NRadEngine::CDialogueSelectChoiceNode::Exit(const ::NRadEngine::SDialogueSelectChoiceNodeData &) {}
__int64 NRadEngine::CDialogueSelectChoiceNode::Update(const ::NRadEngine::SDialogueSelectChoiceNodeData &) { return 0; }
