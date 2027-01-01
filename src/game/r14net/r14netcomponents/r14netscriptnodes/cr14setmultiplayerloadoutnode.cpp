#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14setmultiplayerloadoutnode.h"
namespace NRadEngine { namespace NRadGame {
namespace R14MP { void SetActiveSettingCategory(CSymbol64); }
}}

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetMultiplayerLoadoutNode::CR14SetMultiplayerLoadoutNode() {}

void NRadEngine::NRadGame::CR14SetMultiplayerLoadoutNode::Enter(const ::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData &) {}
void NRadEngine::NRadGame::CR14SetMultiplayerLoadoutNode::Exit(const ::NRadEngine::NRadGame::SR14SetMultiplayerLoadoutNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14SetMultiplayerLoadoutNode::Update(const SR14SetMultiplayerLoadoutNodeData &data) {
    R14MP::SetActiveSettingCategory(data.loadout);
    GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT()->DeferredApplyMPSettings();
    return 0;
}
}}
