#include "game/r14/r14components/r14scriptnodes/cr14hasautosaveexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14HasAutoSaveExpression::CR14HasAutoSaveExpression() {}
namespace NRadEngine { namespace NRadGame {
void CR14HasAutoSaveExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    if (!gs)
        return;
    CR14Game::MT *game = gs->GameMT<CR14Game>();
    if (!game)
        return;
    output.output = game->HasAutoSave() ? 1.0f : 0.0f;
}
}}
