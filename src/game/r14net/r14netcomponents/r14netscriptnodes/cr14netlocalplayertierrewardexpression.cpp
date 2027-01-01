#include "engine/libs/essentials/cmemory.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayertierrewardexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetLocalPlayerTierRewardExpression::operator()(SOutput &output, SScriptThread &context) const {
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetLocalPlayerTierRewardExpression cannot be run on a dedicated server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context.script->name.String(), context.currentnode); } while (0);
CMemory::Fill(&output, 0, sizeof(output));
return;
}
const SR14NetPlayerTierReward *reward = netgame->TierRewardForUser(netgame->UserId());
if (!reward) {
    CMemory::Fill(&output, 0xff, sizeof(output));
    return;
}
output.xp = reward->xp;
if (reward->stat == RAD_SYM("goals"))
    output.stat = "Goals";
 else if (reward->stat == RAD_SYM("assists"))
    output.stat = "Assists";
 else if (reward->stat == RAD_SYM("saves"))
    output.stat = "Saves";
if (reward->tier == RAD_SYM("gold"))
    output.tier = "Gold Medal";
 else if (reward->tier == RAD_SYM("silver"))
    output.tier = "Silver Medal";
 else if (reward->tier == RAD_SYM("bronze"))
    output.tier = "Bronze Medal";
}
}}
