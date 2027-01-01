#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipallmutedexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetVoipAllMutedExpression::operator()(SOutput &output, SScriptThread &thread) const {
CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
SR14NetUserId user(userid);
output.allmuted = netgame->VoipAllMuted(user) != 0;
}
}}
