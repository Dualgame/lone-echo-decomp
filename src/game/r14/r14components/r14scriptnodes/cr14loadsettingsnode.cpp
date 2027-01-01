#include "game/r14/r14components/r14scriptnodes/cr14loadsettingsnode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/sr14gfxsettings.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14LoadSettingsNode::CR14LoadSettingsNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14LoadSettingsNode::Enter(const SR14LoadSettingsNodeData &data) {
    CR14Game::MT *game = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>();
    game->LoadSettings(data.multiplayer);
    ApplyRuntimeGfxSettings(game->GfxSettings());
}
}}

void NRadEngine::NRadGame::CR14LoadSettingsNode::Exit(const ::NRadEngine::NRadGame::SR14LoadSettingsNodeData &) {}
__int64 NRadEngine::NRadGame::CR14LoadSettingsNode::Update(const ::NRadEngine::NRadGame::SR14LoadSettingsNodeData &) { return 0; }
