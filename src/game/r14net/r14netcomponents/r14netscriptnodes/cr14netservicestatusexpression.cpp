#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netservicestatusexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetServiceStatusExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT &netgame = *SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    output.status = netgame.ServiceStatus();
}
}}
