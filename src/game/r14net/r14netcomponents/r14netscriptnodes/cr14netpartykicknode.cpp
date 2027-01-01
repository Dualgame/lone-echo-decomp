#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartykicknode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetPartyKickNode::Enter(const ::NRadEngine::NRadGame::SR14NetPartyKickNodeData &) {}

void NRadEngine::NRadGame::CR14NetPartyKickNode::Exit(const ::NRadEngine::NRadGame::SR14NetPartyKickNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14NetPartyKickNode::Update(const SR14NetPartyKickNodeData &data) {
    if (data.index == 0xffffffff) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPartyKick unassigned index ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), context->currentnode); } while (0);
        return 0;
    }
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame)
        netgame->DeferredPartyKick(data.index);
    return 0;
}
}
