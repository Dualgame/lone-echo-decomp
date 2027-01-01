#include "engine/libs/components/scriptnodes/cdialoguesceneisplayingexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/cdialoguescenecs.h"
namespace NRadEngine {
void CDialogueSceneIsPlayingExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CDialogueSceneCS::MT *dcs = 0;
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs)
        output.output = dcs->IsSceneCurrent(scenename) != 0;
}
}
