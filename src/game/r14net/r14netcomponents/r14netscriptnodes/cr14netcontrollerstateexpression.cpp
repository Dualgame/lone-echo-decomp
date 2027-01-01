#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcontrollerstateexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetControllerStateExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *game = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    const SR14NetUserId netuserid(userid);
    if (game->HasUser(netuserid))
        output.output = game->InputState(netuserid);
    else
        output.output = 0;
}
}}
