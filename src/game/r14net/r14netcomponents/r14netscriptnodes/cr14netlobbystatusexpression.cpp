#include "engine/libs/essentials/cmemory.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlobbystatusexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetLobbyStatusExpression::operator()(SOutput &output, SScriptThread &context) const {
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
const unsigned __int64 status = netgame->LobbyStatus();
CMemory::Fill(&output, 0, sizeof(output));
switch (status) {
case 0:
    output.idle = true;
    break;
case 1:
    output.menu = true;
    break;
case 2:
    output.browser = true;
    break;
case 3:
    output.finding = true;
    break;
case 4:
    output.registering = true;
    break;
case 5:
    output.creating = true;
    break;
case 6:
    output.joinqueued = true;
    break;
case 7:
    output.joinpending = true;
    break;
case 8:
    output.joined = true;
    break;
case 9:
    output.startingsession = true;
    break;
case 10:
    output.ingame = true;
    break;
case 11:
    output.completed = true;
    break;
case 13:
    output.creationfailed = true;
    break;
case 14:
    output.connectionfailed = true;
    break;
case 15:
    output.joinerrorinternal = true;
    break;
case CR14NetLobby::eJoinErrorLobbyInvalid:
    output.joinerrorinvalidlobby = true;
    break;
case 17:
    output.joinerrortimeout = true;
    break;
case CR14NetLobby::eJoinErrorLobbyFull:
    output.joinerrorlobbyfull = true;
    break;
case CR14NetLobby::eGameFailed:
    output.gamefailed = true;
    break;
case 12:
    output.terminated = true;
    break;
case (unsigned __int64)-1:
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Net Lobby has not been initialized yet"); } while (0);
    break;
default:
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unimplemented lobby status %llu", status); } while (0);
    break;
}
}
}}
