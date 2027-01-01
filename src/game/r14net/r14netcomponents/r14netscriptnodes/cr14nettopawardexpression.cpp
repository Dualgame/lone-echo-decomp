#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettopawardexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetTopAwardExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *game = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    const SR14NetPlayerTopAward &award = game->TopAward(index);
    output.statval = (int)award.statval;
    output.playername = award.displayname;
    output.userid = award.userid.ToSymbol();
    if (award.name == RAD_SYM("bruiser"))
        output.name = "BRUISER";
    else if (award.name == RAD_SYM("long_shot"))
        output.name = "LONG SHOT";
    else if (award.name == RAD_SYM("bouncer"))
        output.name = "BOUNCER";
    else if (award.name == RAD_SYM("thief"))
        output.name = "THIEF";
    else if (award.name == RAD_SYM("team_player"))
        output.name = "TEAM PLAYER";
    else if (award.name == RAD_SYM("guardian"))
        output.name = "GUARDIAN";
    else if (award.name == RAD_SYM("jouster"))
        output.name = "JOUSTER";
    else if (award.name == RAD_SYM("unrelenting"))
        output.name = "UNRELENTING";
    else if (award.name == RAD_SYM("speedster"))
        output.name = "SPEEDSTER";
    else if (award.name == RAD_SYM("unstoppable"))
        output.name = "UNSTOPPABLE";
    else if (award.name == RAD_SYM("greedy"))
        output.name = "GREEDY";
    else if (award.name == RAD_SYM("eagle_eye"))
        output.name = "EAGLE EYE";
    else if (award.name == RAD_SYM("quick_reflexes"))
        output.name = "QUICK REFLEXES";
    else if (award.name == RAD_SYM("long_arm"))
        output.name = "LONG ARM";
    else if (award.name == RAD_SYM("interceptor"))
        output.name = "INTERCEPTOR";
    else if (award.name == RAD_SYM("dunker"))
        output.name = "DUNKER";
    else if (award.name == RAD_SYM("hat_tricker"))
        output.name = "HAT TRICKER";
    else if (award.name == RAD_SYM("mvp"))
        output.name = "MVP";
    if (award.stat == RAD_SYM("stuns"))
        output.stat = "STUNS";
    else if (award.stat == RAD_SYM("threepointgoals"))
        output.stat = "3 POINTERS";
    else if (award.stat == RAD_SYM("bouncegoals"))
        output.stat = "BOUNCE GOALS";
    else if (award.stat == RAD_SYM("steals"))
        output.stat = "STEALS";
    else if (award.stat == RAD_SYM("assists"))
        output.stat = "ASSISTS";
    else if (award.stat == RAD_SYM("saves"))
        output.stat = "SAVES";
    else if (award.stat == RAD_SYM("joustswon"))
        output.stat = "JOUSTS WON";
    else if (award.stat == RAD_SYM("unrelenting"))
        output.stat = "UNRELENTING";
    else if (award.stat == RAD_SYM("shotsongoal"))
        output.stat = "SHOTS ON GOAL";
    else if (award.stat == RAD_SYM("highestspeed"))
        output.stat = "HIGHEST SPEED";
    else if (award.stat == RAD_SYM("goals"))
        output.stat = "GOALS";
    else if (award.stat == RAD_SYM("longestpossession"))
        output.stat = "LONGEST POSSESSION";
    else if (award.stat == RAD_SYM("eagle_eye"))
        output.stat = "EAGLE EYE";
    else if (award.stat == RAD_SYM("passes"))
        output.stat = "PASSES";
    else if (award.stat == RAD_SYM("catches"))
        output.stat = "CATCHES";
    else if (award.stat == RAD_SYM("clears"))
        output.stat = "CLEARS";
    else if (award.stat == RAD_SYM("interceptions"))
        output.stat = "INTERCEPTIONS";
    else if (award.stat == RAD_SYM("onepointgoals"))
        output.stat = "1 POINTERS";
    else if (award.stat == RAD_SYM("hattricks"))
        output.stat = "HAT TRICKS";
    else if (award.stat == RAD_SYM("score"))
        output.stat = "score";
}
}}
