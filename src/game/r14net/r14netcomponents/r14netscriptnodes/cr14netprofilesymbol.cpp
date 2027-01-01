#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofilesymbol.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine { namespace NRadGame {
void CR14NetProfileSymbol::operator()(SOutput &output, SScriptThread &context) const {
    CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame) {
        const CJson *profile = netgame->Profile(UserAccountID(static_cast<unsigned __int64>(accountid)));
        if (profile) {
            CFixedStringT<64> path;
            if (profilestat)
                path.SPrintF("profile_stats|%s|val", key.Ascii());
            else
                path = key;
            const CSymbol64 field = TmpSym(path.Ascii());
            output.exists = profile->IsSymbol(field) != 0;
            output.output = profile->Symbol(field, kEmptySymbol);
        }
    }
}
}}
