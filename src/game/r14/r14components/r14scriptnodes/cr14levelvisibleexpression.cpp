#include "game/r14/r14components/r14scriptnodes/cr14levelvisibleexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14LevelVisibleExpression::operator()(SOutput &output, SScriptThread &thread) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, level);
    if (gs)
        output.output = gs->Visible() != 0;
}
}}
