#include "game/r14/r14components/r14scriptnodes/cr14teleportvrnode.h"
#include "game/cncagamespace.h"
#include "engine/libs/numerics/ctransf.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14TeleportVRNode::CR14TeleportVRNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14TeleportVRNode::Enter(const SR14TeleportVRNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actor, gs, actor)) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context->script->name.String(), "R14TeleportVRNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
        return;
    }
    CTransfQ worldxf(data.targetposition, data.targetrotation);
    CTransfQ leveltoworld;
    GameSpaceMT(kEmptySymbol)->ComputeLevelToWorld(leveltoworld);
    worldxf.Append(leveltoworld);
    gs->DeferredWorldTeleport(actor, worldxf);
}
}}

void NRadEngine::NRadGame::CR14TeleportVRNode::Exit(const ::NRadEngine::NRadGame::SR14TeleportVRNodeData &) {}
__int64 NRadEngine::NRadGame::CR14TeleportVRNode::Update(const ::NRadEngine::NRadGame::SR14TeleportVRNodeData &) { return 0; }
