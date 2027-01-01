#include "engine/libs/components/scriptnodes/cdialoguescenehasfinishedexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/cdialoguescenecs.h"
namespace NRadEngine {
void CDialogueSceneHasFinishedExpression::operator()(SOutput &output, SScriptThread &context) const {
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs)
        output.output = dcs->HasSceneFinished(scenename) ? 1.0f : 0.0f;
}
}
