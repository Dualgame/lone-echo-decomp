#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyinvitableuserexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetPartyInvitableUserExpression::operator()(SOutput &output, SScriptThread &context) const {
if (index == 0xffffffff) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPartyInvitableUser unassigned index ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context.script->name.String(), context.currentnode); } while (0);
return;
}
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
output.id = CSymbol64(static_cast<unsigned __int64>(netgame->PartyInvitableUserId(index)));
output.name = netgame->PartyInvitableUserName(index);
output.status = netgame->PartyInvitableUserStatus(index);
}
}
}}
