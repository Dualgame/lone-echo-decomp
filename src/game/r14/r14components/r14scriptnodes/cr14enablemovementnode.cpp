#include "game/r14/r14components/r14scriptnodes/cr14enablemovementnode.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableMovementNode::CR14EnableMovementNode() {}
void NRadEngine::NRadGame::CR14EnableMovementNode::Enter(const ::NRadEngine::NRadGame::SR14EnableMovementNodeData &) {}

void NRadEngine::NRadGame::CR14EnableMovementNode::Exit(const ::NRadEngine::NRadGame::SR14EnableMovementNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14EnableMovementNode::Update(const SR14EnableMovementNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    ComponentHandle(hplayer, CR14Utils::kActorIDPlayer, CR14PlayerNavCS::Identity_());
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *cs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        cs->DeferredEnableFeature(hplayer.Component(), eR14PCFMovement, (ER14PlayerDisableCategory)data.disablecategory, data.enable);
    } else {
        do {
            CFixedStringT<256> actorname_(CR14Utils::kActorIDPlayer.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14EnableMovementNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CR14PlayerNavCS::Identity_().String());
            } while (0);
        } while (0);
    }
    return 0;
}
}}
