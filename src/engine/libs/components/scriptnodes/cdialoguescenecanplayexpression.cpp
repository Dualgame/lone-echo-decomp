#include "engine/libs/components/scriptnodes/cdialoguescenecanplayexpression.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
namespace NRadEngine {
void CDialogueSceneCanPlayExpression::operator()(SOutput &output, SScriptThread &context) const {
    CDialogueSceneCS::MT *cs = 0;
    for (CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol); gamespace && !cs; gamespace = gamespace->ParentMT())
        cs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
    if (cs) {
        SDialogueScene scene;
        scene.scenetype = scenetype;
        output.output = cs->CanPlay(channel, scene) != 0;
    }
}
}
