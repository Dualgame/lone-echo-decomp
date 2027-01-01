#include "engine/libs/components/scriptnodes/cactivecheckpointexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CActiveCheckpointExpression::CActiveCheckpointExpression() {}
namespace NRadEngine {
void CActiveCheckpointExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = kEmptySymbol;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gs)
        return;
    const CncaGameMT *game = gs->GameMT();
    if (!game)
        return;
    output.output = game->ActiveCheckpoint();
}
}
