#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netghostplayernode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
void NRadEngine::NRadGame::CR14NetGhostPlayerNode::Enter(const ::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData &) {}

void NRadEngine::NRadGame::CR14NetGhostPlayerNode::Exit(const ::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetGhostPlayerNode::Update(const SR14NetGhostPlayerNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetGhostPlayerNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
netgame->DeferredGhostPlayer(SR14NetUserId(data.userid), data.ghost);
return 0;
}
}}
