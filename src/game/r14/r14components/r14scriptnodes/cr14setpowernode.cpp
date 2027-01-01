#include "game/r14/r14components/r14scriptnodes/cr14setpowernode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14powercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetPowerNode::CR14SetPowerNode() {}
void NRadEngine::NRadGame::CR14SetPowerNode::Enter(const ::NRadEngine::NRadGame::SR14SetPowerNodeData &) {}

void NRadEngine::NRadGame::CR14SetPowerNode::Exit(const ::NRadEngine::NRadGame::SR14SetPowerNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14SetPowerNode::Update(const SR14SetPowerNodeData &data) {
    CncaGameSpace::MT *gamespace;
    SActor actor;
    if (!Actor(data.actorname, gamespace, actor)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetPower couldn't find actor %s", data.actorname.String()); } while (0);
        return 0;
    }
    CR14PowerCS::MT *powercs = gamespace->FindComponentSystemMT<CR14PowerCS>();
    if (powercs) {
        SCompactPoolHandle h = powercs->Component(actor, data.componentname);
        if (powercs->IsComponentValid(h)) {
            float power = data.increment ? powercs->Power(h, 1) + data.power : data.power;
            powercs->DeferredSetPower(h, power);
        } else if (data.componentname == SR14PowerCD::SProperties::DefaultName())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetPowerNode couldn't find Power on actor %s", data.actorname.String()); } while (0);
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetPowerNode couldn't find component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to find component system in level, no Power components found"); } while (0);
    return 0;
}
}
