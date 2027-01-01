#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netchangeteamnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/json/json.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14netuserevents.h"
namespace NRadEngine { namespace NRadGame {
CR14NetChangeTeamNode::CR14NetChangeTeamNode() {}

void CR14NetChangeTeamNode::Enter(const SR14NetChangeTeamNodeData &data) {
    CR14NetGameMT &netgame = *GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();

    SR14NetUserAssignTeamRequest changeteamreq;
    changeteamreq.Send(netgame, data.newteamidx);
}

void CR14NetChangeTeamNode::Exit(const SR14NetChangeTeamNodeData &data) {}
unsigned int CR14NetChangeTeamNode::Update(const SR14NetChangeTeamNodeData &data) { return 0; }
}}
