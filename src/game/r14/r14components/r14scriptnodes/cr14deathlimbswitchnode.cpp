#include "game/r14/r14components/r14scriptnodes/cr14deathlimbswitchnode.h"
#include "game/r14/r14components/cr14playernavcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14DeathLimbSwitchNode::CR14DeathLimbSwitchNode() {}
void NRadEngine::NRadGame::CR14DeathLimbSwitchNode::Enter(const ::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData &) {}

void NRadEngine::NRadGame::CR14DeathLimbSwitchNode::Exit(const ::NRadEngine::NRadGame::SR14DeathLimbSwitchNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14DeathLimbSwitchNode::Update(const SR14DeathLimbSwitchNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    ComponentHandle(hplayer, data.actorname, data.componentname);
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *cs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        const __int64 limb = cs->LastDeathLimb(hplayer.Component());
        return limb >= eR14DamageLimbCount ? 0 : limb;
    } else {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14DeathLimbSwitchNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    }
    return -1;
}
}}
