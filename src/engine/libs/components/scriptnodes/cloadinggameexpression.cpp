#include "engine/libs/components/scriptnodes/cloadinggameexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CLoadingGameExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->LoadingSaveData() != 0;
}
}
