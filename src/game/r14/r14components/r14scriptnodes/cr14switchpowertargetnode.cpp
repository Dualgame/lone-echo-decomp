#include "game/r14/r14components/r14scriptnodes/cr14switchpowertargetnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14components/cr14powercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SwitchPowerTargetNode::CR14SwitchPowerTargetNode() {}
void NRadEngine::NRadGame::CR14SwitchPowerTargetNode::Enter(const ::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData &) {}

void NRadEngine::NRadGame::CR14SwitchPowerTargetNode::Exit(const ::NRadEngine::NRadGame::SR14SwitchPowerTargetNodeData &) {}
namespace NRadEngine {
unsigned int NRadGame::CR14SwitchPowerTargetNode::Update(const SR14SwitchPowerTargetNodeData &data) {
    CncaGameSpace::MT *gamespace;
    SActor actor;
    if (!Actor(data.actorname, gamespace, actor)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SwitchPowerTarget couldn't find actor %s", data.actorname.String()); } while (0);
        return 0;
    }
    CR14PowerCS::MT *powercs = gamespace->FindComponentSystemMT<CR14PowerCS>();
    if (powercs) {
        SCompactPoolHandle h = powercs->Component(actor, data.componentname);
        if (powercs->IsComponentValid(h)) {
            RAD_ASSERT(data.group >= 0 && data.group <= SR14PowerCD::ePowerTargetPrev);
            powercs->DeferredSwitchTargetGroup(h, (SR14PowerCD::EPowerTargetGroup)data.group);
        } else if (data.componentname == SR14PowerCD::SProperties::DefaultName())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SwitchPowerTargetNode couldn't find Power on actor %s", data.actorname.String()); } while (0);
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SwitchPowerTargetNode couldn't find component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to find component system in level, no Power components found"); } while (0);
    return 0;
}
}
