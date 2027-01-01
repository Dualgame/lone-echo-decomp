#include "game/r14/r14components/r14scriptnodes/cr14deathreasonswitchnode.h"
#include "game/r14/r14components/cr14playernavcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14DeathReasonSwitchNode::CR14DeathReasonSwitchNode() {}
void NRadEngine::NRadGame::CR14DeathReasonSwitchNode::Enter(const ::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData &) {}

void NRadEngine::NRadGame::CR14DeathReasonSwitchNode::Exit(const ::NRadEngine::NRadGame::SR14DeathReasonSwitchNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14DeathReasonSwitchNode::Update(const SR14DeathReasonSwitchNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    ComponentHandle(hplayer, data.actorname, data.componentname);
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *cs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        const __int64 reason = cs->LastDeathReason(hplayer.Component());
        return reason >= eR14DamageTypeCount ? eR14DamageTypeCount : reason;
    } else {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14DeathReasonSwitchNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    }
    return -1;
}
}}
