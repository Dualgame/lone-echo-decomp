#include "engine/libs/components/scriptnodes/cdialoguesceneabortnode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"

NRadEngine::CDialogueSceneAbortNode::CDialogueSceneAbortNode() {}

namespace NRadEngine {
void CDialogueSceneAbortNode::Enter(const SDialogueSceneAbortNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredAbortScene(data.scenename);
        marker = dcs->DeferredMethodMarker();
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to abort dialogue scene '%s'", data.scenename.String());
        } while (0);
}
}
void NRadEngine::CDialogueSceneAbortNode::Exit(const ::NRadEngine::SDialogueSceneAbortNodeData &) {}

namespace NRadEngine {
__int64 CDialogueSceneAbortNode::Update(const SDialogueSceneAbortNodeData &data) {
    if (!marker.Ready())
        return -1;
    return 0;
}
}
