#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcreatematchnode.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetCreateMatchNode::Enter(const ::NRadEngine::NRadGame::SR14NetCreateMatchNodeData &) {}

void NRadEngine::NRadGame::CR14NetCreateMatchNode::Exit(const ::NRadEngine::NRadGame::SR14NetCreateMatchNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14NetCreateMatchNode::Update(const SR14NetCreateMatchNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame) {
        if (netgame->LobbyStatus() <= 2 || netgame->LobbyStatus() >= 10)
            netgame->DeferredCreateMatch(data.settings);
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetCreateMatch can't create while in lobby state %llu ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                                netgame->LobbyStatus(), context->script->name.String(), context->currentnode); } while (0);
    }
    return 0;
}
}
