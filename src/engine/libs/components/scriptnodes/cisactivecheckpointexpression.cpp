#include "engine/libs/components/scriptnodes/cisactivecheckpointexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CIsActiveCheckpointExpression::CIsActiveCheckpointExpression() : checkpoint(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine {
void CIsActiveCheckpointExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gs)
        return;
    const CncaGameMT *game = gs->GameMT();
    if (!game)
        return;
    output.output = game->ActiveCheckpoint() == checkpoint ? 1.0f : 0.0f;
}
}
