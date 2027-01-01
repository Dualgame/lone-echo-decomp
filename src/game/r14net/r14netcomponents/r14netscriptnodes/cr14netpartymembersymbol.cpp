#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymembersymbol.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetPartyMemberSymbol::operator()(SOutput &output, SScriptThread &context) const {
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
const CJson *data = netgame->PartyMemberData(index);
if (data) {
CFixedStringT<64> path;
if (profilestat)
    path.SPrintF("profile_stats|%s|val", key.Ascii());
else
    path = key;
output.exists = data->IsSymbol(path.Ascii()) != 0;
output.output = data->Symbol(path.Ascii(), kEmptySymbol, 0);
}
}
}
}}
