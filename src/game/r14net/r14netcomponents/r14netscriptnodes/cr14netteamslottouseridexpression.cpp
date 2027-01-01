#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netteamslottouseridexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/sr14netuserid.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::CR14NetTeamSlotToUserIdExpression() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetTeamSlotToUserIdExpression::operator()(SOutput &output, SScriptThread &thread) const {
CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
    const SR14NetUserId userid = netgame->UserId(teamidx, teamslot);
    const SActorGUID actorguid = netgame->UserActor(userid);
    output.userid = userid.ToSymbol();
    output.actor = actorguid.Valid() ? gs->ActorName(actorguid.actor) : kEmptySymbol;
}
}}
