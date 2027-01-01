#include "game/r14/r14components/r14scriptnodes/cr14enablekillvolumenode.h"
#include "game/r14/r14components/cr14killvolcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableKillVolumeNode::CR14EnableKillVolumeNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14EnableKillVolumeNode::Enter(const SR14EnableKillVolumeNodeData &data) {
    CncaGameSpace::MT *gs;
    SActor actor;
    Actor(data.actor, gs, actor);
    CR14KillVolCS::MT *killcs = gs ? gs->FindComponentSystemMT<CR14KillVolCS>() : nullptr;
    const SCompactPoolHandle handle = killcs ? killcs->Component(actor, data.component) : SCompactPoolHandle();
    if (!handle.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14EnableKillVolumeNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    killcs->DeferredEnableKill(handle, data.enable);
}
}}

void NRadEngine::NRadGame::CR14EnableKillVolumeNode::Exit(const ::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14EnableKillVolumeNode::Update(const ::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData &) { return 0; }
