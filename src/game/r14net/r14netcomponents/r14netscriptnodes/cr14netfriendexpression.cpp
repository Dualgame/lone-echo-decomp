#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfriendexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetFriendExpression::operator()(SOutput &output, SScriptThread &context) const {
if (index == 0xffffffff) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetFriend unassigned index ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context.script->name.String(), context.currentnode); } while (0);
return;
}
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
output.id = CSymbol64(static_cast<unsigned __int64>(netgame->FriendId(index)));
output.name = netgame->FriendName(index);
output.status = netgame->FriendStatus(index);
output.invitableuserindex = netgame->PartyInvitableUser(UserAccountID(static_cast<unsigned __int64>(output.id)));
output.invitable = output.invitableuserindex != 0xffffffff;
}
}
}}
