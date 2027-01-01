#include "game/r14/r14components/r14scriptnodes/cr14gameexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine { namespace NRadGame {
void CR14GameExpression::operator()(SOutput &output, SScriptThread &thread) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    const CR14Game::MT *game = gs->GameMT<CR14Game>();
    output.vrenabled = !CGlobal<CR14Game>()->NoVR();
    output.demo = game->Demo() != 0;
    output.ismultiplayerapp = game->MultiplayerApp() != 0;
    output.newplayerexperience = game->NewPlayerExperience() != 0;
    output.branding = game->Branding() != 0;
}
}}
