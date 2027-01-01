#include "game/r14/r14components/r14scriptnodes/cr14usenewplayerexperienceexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14UseNewPlayerExperienceExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = false;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    if (!gs)
        return;
    CR14Game::MT *game = gs->GameMT<CR14Game>();
    if (!game)
        return;
    const unsigned int newplayerexperience = game->NewPlayerExperience();
    game->ClearNewPlayerExperience();
    output.output = newplayerexperience ? true : false;
}
}}
