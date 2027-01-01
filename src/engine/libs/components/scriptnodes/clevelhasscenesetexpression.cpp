#include "engine/libs/components/scriptnodes/clevelhasscenesetexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"

NRadEngine::CLevelHasSceneSetExpression::CLevelHasSceneSetExpression() : levelname(::NRadEngine::CSymbol64((__int64)-1)), setname(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine {
void CLevelHasSceneSetExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, levelname);
    if (!gs)
        return;
    unsigned int setidx = gs->LookupSceneSetSet(setname);
    if (setidx == 0xffffffff)
        setidx = gs->LookupSceneSetGroup(setname);
    output.output = setidx != 0xffffffff ? 1.0f : 0.0f;
}
}
