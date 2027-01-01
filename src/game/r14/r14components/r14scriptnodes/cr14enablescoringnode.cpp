#include "game/r14/r14components/r14scriptnodes/cr14enablescoringnode.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14components/cr14flagcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableScoringNode::CR14EnableScoringNode() {}
void NRadEngine::NRadGame::CR14EnableScoringNode::Enter(const ::NRadEngine::NRadGame::SR14EnableScoringNodeData &) {}

void NRadEngine::NRadGame::CR14EnableScoringNode::Exit(const ::NRadEngine::NRadGame::SR14EnableScoringNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14EnableScoringNode::Update(const SR14EnableScoringNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs == nullptr) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, *context, "CR14EnableScoringNode - couldn't find gamespace %s", data.level.String());
        } while (0);
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context->script->name.String(), "CR14EnableScoringNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
        return 0;
    }
    CLocalComponentHandle<CR14FlagCS> hflag;
    hflag.Find(gs, data.actor, kEmptySymbol);
    if (hflag.Valid()) {
        CR14FlagCS::MT *flagcs = hflag.ComponentSystem<CR14FlagCS>();
        flagcs->DeferredEnableScoring(hflag.Component(), data.enable);
    } else {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context->script->name.String(), "CR14EnableScoringNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
    }
    return 0;
}
}}
