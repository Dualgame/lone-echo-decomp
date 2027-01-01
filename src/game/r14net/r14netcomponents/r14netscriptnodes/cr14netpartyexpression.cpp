#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/netservice/cnsisocial.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetPartyExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *net = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (net) {
        output.ready = net->PartyStatus() == eReady;
        output.creating = net->PartyStatus() == eCreating;
        output.joining = net->PartyStatus() == eJoining;
        output.ishost = net->PartyIsHost() ? true : false;
        output.count = net->PartyCount();
        output.team = net->PartyTeam();
    }
}
}}
