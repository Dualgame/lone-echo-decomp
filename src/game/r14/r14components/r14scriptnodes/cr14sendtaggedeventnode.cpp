#include "game/r14/r14components/r14scriptnodes/cr14sendtaggedeventnode.h"
#include "game/r14/r14components/cr14tagcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SendTaggedEventNode::CR14SendTaggedEventNode() {}

namespace NRadEngine {
void NRadGame::CR14SendTaggedEventNode::Enter(const SR14SendTaggedEventNodeData &data) {
    CR14TagCS *tagcs = GameSpaceMT(kEmptySymbol)->FindComponentSystemMT<CR14TagCS>();
    if (tagcs)
        tagcs->SendTaggedEvent(data.event, data.tag);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Attempting to send tagged event '%s', tag '%s' in a gamespace '%s' that has no tag components.", data.event.String(), data.tag.String(),
                            GameSpaceMT(kEmptySymbol)->LevelName().String()); } while (0);
}
}

void NRadEngine::NRadGame::CR14SendTaggedEventNode::Exit(const ::NRadEngine::NRadGame::SR14SendTaggedEventNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SendTaggedEventNode::Update(const ::NRadEngine::NRadGame::SR14SendTaggedEventNodeData &) { return 0; }
