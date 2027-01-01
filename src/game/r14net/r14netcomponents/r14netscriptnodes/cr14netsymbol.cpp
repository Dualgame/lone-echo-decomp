#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsymbol.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetSymbol::operator()(SOutput &output, SScriptThread &thread) const {
CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
const SComponentID scriptid = SComponentNodeUtils::ScriptComponentID(thread);
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
CSymbol64 symbol = name;
if (instanced) {
CFixedStringT<64> instancedname;
instancedname.SPrintF("%llx|%llu|%llx|%llx", (unsigned __int64)gs->LevelName(), (unsigned __int64)scriptid.actor, (unsigned __int64)scriptid.componentname,
                      (unsigned __int64)symbol);
symbol = instancedname.ToSymbol(1, 0);
}
output.value_out = netgame->Symbol(symbol);
}
}}
