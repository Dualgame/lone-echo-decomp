#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsaveloadoutnode.h"
void NRadEngine::NRadGame::CR14NetSaveLoadoutNode::Enter(const ::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData &) {}

void NRadEngine::NRadGame::CR14NetSaveLoadoutNode::Exit(const ::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetSaveLoadoutNode::Update(const SR14NetSaveLoadoutNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame->IsDedicated()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetSaveLoadoutNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n", context->script->name.String(), context->currentnode); } while (0);
    } else {
        netgame->DeferredSaveLoadout();
    }
    return 0;
}
}}
