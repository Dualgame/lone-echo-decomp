#include "game/r14/r14components/r14scriptnodes/cr14overridetouchblendernode.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14OverrideTouchBlenderNode::CR14OverrideTouchBlenderNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14OverrideTouchBlenderNode::Enter(const SR14OverrideTouchBlenderNodeData &data) {
    ComponentHandle(hblender, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (data.enable) {
        if (data.leftthumb)
            ovr.mask |= 1;
        if (data.leftindex)
            ovr.mask |= 2;
        if (data.lefttrigger)
            ovr.mask |= 4;
        if (data.rightthumb)
            ovr.mask |= 8;
        if (data.rightindex)
            ovr.mask |= 0x10;
        if (data.righttrigger)
            ovr.mask |= 0x20;
        ovr.overrides[0] = data.leftthumbval;
        ovr.overrides[1] = data.leftindexval;
        ovr.overrides[2] = data.lefttriggerval;
        ovr.overrides[3] = data.rightthumbval;
        ovr.overrides[4] = data.rightindexval;
        ovr.overrides[0] = data.righttriggerval;
    }
}
}}

void NRadEngine::NRadGame::CR14OverrideTouchBlenderNode::Exit(const ::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14OverrideTouchBlenderNode::Update(const SR14OverrideTouchBlenderNodeData &data) {
    if (!hblender.Valid()) {
        do {
            CFixedStringT<256> actorname_(RAD_SYM("Player").String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14OverrideTouchBlenderNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("CR14TouchAnimBlendersCS").String());
            } while (0);
        } while (0);
        return 0;
    }
    if (data.enable)
        hblender.ComponentSystem<CR14TouchAnimBlendersCS>()->DeferredSetOverride(ovr);
    else
        hblender.ComponentSystem<CR14TouchAnimBlendersCS>()->DeferredClearOverride();
    return 0;
}
}}
