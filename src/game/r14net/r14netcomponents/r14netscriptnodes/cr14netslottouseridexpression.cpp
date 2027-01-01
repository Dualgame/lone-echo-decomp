#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netslottouseridexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSlotToUserIdExpression::CR14NetSlotToUserIdExpression() {}

namespace NRadEngine { namespace NRadGame {
void CR14NetSlotToUserIdExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    const CR14NetGameMT *game = gs->GameMT<CR14Game>()->NetGameMT();
    const SR14NetUserId userid = game->UserId(slot);
    const SActorGUID actorguid = game->UserActor(userid);
    output.userid = userid.ToSymbol();
    output.actor = actorguid.Valid() ? gs->ActorName(actorguid.actor) : kEmptySymbol;
}
}}
