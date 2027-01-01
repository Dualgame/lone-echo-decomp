#include "game/r14/r14components/r14scriptnodes/cr14removeradiationreadoutnode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RemoveRadiationReadoutNode::CR14RemoveRadiationReadoutNode() {}
void NRadEngine::NRadGame::CR14RemoveRadiationReadoutNode::Enter(const ::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData &) {}

void NRadEngine::NRadGame::CR14RemoveRadiationReadoutNode::Exit(const ::NRadEngine::NRadGame::SR14RemoveRadiationReadoutNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14RemoveRadiationReadoutNode::Update(const SR14RemoveRadiationReadoutNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT();
    CR14RadiationReadoutCS::MT *cs = gs->FindComponentSystemMT<CR14RadiationReadoutCS>();
    CncaGameSpace::MT *actorgs;
    SActor actor;
    if (!SComponentNodeUtils::Actor(*context, data.actor, actorgs, actor)) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context->script->name.String(), "CR14RemoveRadiationReadoutNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
        return 0;
    }
    const CComponentHandle<CR14RadiationReadoutCS> hreadout(gs, actor, kEmptySymbol);
    cs->DeferredRemove(hreadout);
    return 0;
}
}}
