#include "game/r14/r14components/r14scriptnodes/cr14savesettingsnode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SaveSettingsNode::CR14SaveSettingsNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14SaveSettingsNode::Enter(const SR14SaveSettingsNodeData &data) {
    GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->SaveSettings(data.multiplayer);
}
}}

void NRadEngine::NRadGame::CR14SaveSettingsNode::Exit(const ::NRadEngine::NRadGame::SR14SaveSettingsNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SaveSettingsNode::Update(const ::NRadEngine::NRadGame::SR14SaveSettingsNodeData &) { return 0; }
