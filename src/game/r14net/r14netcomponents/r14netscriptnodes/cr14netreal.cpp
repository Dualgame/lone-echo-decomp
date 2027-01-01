#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netreal.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine { namespace NRadGame {
void CR14NetReal::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    const SComponentID scriptid = SComponentNodeUtils::ScriptComponentID(context);
    CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
    CSymbol64 valuename = name;
    if (instanced) {
        CFixedStringT<64> instancedname;
        instancedname.SPrintF("%llx|%llu|%llx|%llx", (unsigned __int64)gs->LevelName(), (unsigned __int64)scriptid.actor, (unsigned __int64)scriptid.componentname,
                              (unsigned __int64)valuename);
        valuename = instancedname.ToSymbol(1, 0);
    }
    output.value_out = netgame->Real(valuename);
}
}}
