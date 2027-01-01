#include "game/r14/r14components/r14scriptnodes/cr14ise32016demoexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsE32016DemoExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    if (!gs)
        return;
    CR14Game::MT *game = gs->GameMT<CR14Game>();
    if (!game)
        return;
    output.output = game->Demo() ? 1.0f : 0.0f;
}
}}
