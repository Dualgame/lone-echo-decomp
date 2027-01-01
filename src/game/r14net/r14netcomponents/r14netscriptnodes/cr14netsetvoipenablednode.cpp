#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetvoipenablednode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSetVoipEnabledNode::CR14NetSetVoipEnabledNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetSetVoipEnabledNode::Enter(const SR14NetSetVoipEnabledNodeData &data) {
    CR14NetGameMT &net = *GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    net.DeferredSetVoipEnabled(data.slot, data.enabled);
}
}}

void NRadEngine::NRadGame::CR14NetSetVoipEnabledNode::Exit(const ::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetSetVoipEnabledNode::Update(const ::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData &) { return 0; }
