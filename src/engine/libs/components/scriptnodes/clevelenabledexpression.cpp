#include "engine/libs/components/scriptnodes/clevelenabledexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"

NRadEngine::CLevelEnabledExpression::CLevelEnabledExpression() : levelname(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine {
void CLevelEnabledExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gs)
        return;
    const CncaGameMT *game = gs->GameMT();
    if (!game)
        return;
    output.output = game->IsGameSpaceEnabled(levelname) ? 1.0f : 0.0f;
}
}
