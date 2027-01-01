#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14leavempgamenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14LeaveMPGameNode::CR14LeaveMPGameNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14LeaveMPGameNode::Enter(const SR14LeaveMPGameNodeData &data) {
    GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->ScheduleQuitToMain();
}
}}

void NRadEngine::NRadGame::CR14LeaveMPGameNode::Exit(const ::NRadEngine::NRadGame::SR14LeaveMPGameNodeData &) {}
__int64 NRadEngine::NRadGame::CR14LeaveMPGameNode::Update(const ::NRadEngine::NRadGame::SR14LeaveMPGameNodeData &) { return 0; }
