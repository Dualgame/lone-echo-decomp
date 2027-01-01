#include "engine/libs/components/scriptnodes/cloadinglevelsexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CLoadingLevelsExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    output.output = gs && gs->LoadingLevels();
}
}
