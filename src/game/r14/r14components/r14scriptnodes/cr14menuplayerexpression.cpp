#include "game/r14/r14components/r14scriptnodes/cr14menuplayerexpression.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14MenuPlayerCS> hmenu;
    SComponentNodeUtils::ComponentHandle(context, hmenu, name, kEmptySymbol);
    if (hmenu.Valid()) {
        CR14MenuPlayerCS::MT *cs = hmenu.ComponentSystem<CR14MenuPlayerCS>();
        SCompactPoolHandle component = hmenu.Component();
        CTransfQS lhand = cs->FinalLeftHandTransform(component, 1);
        CTransfQS rhand = cs->FinalRightHandTransform(component, 1);
        output.lhandpos = lhand.T();
        output.lhandori = lhand.R();
        output.rhandpos = rhand.T();
        output.rhandori = rhand.R();
    }
}
}}
