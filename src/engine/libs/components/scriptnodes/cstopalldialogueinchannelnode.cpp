#include "engine/libs/components/scriptnodes/cstopalldialogueinchannelnode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CStopAllDialogueInChannelNode::CStopAllDialogueInChannelNode() {}

namespace NRadEngine {
void CStopAllDialogueInChannelNode::Enter(const SStopAllDialogueInChannelNodeData &data) {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        dcs->DeferredStopAllDialogueInChannel(data.channel);
        marker = dcs->DeferredMethodMarker();
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "[DIALOGUE] Couldn't be stopped because there is no dialogue system");
        } while (0);
}
}

void NRadEngine::CStopAllDialogueInChannelNode::Exit(const ::NRadEngine::SStopAllDialogueInChannelNodeData &) {}

namespace NRadEngine {
__int64 CStopAllDialogueInChannelNode::Update(const SStopAllDialogueInChannelNodeData &)
{
    if (marker.Ready())
        return 0;
    return -1;
}
}
