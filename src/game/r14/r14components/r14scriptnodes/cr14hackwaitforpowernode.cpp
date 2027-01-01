#include "game/r14/r14components/r14scriptnodes/cr14hackwaitforpowernode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/components/sactor.h"
#include "game/r14/r14components/cr14powercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14HackWaitForPowerNode::CR14HackWaitForPowerNode() {}
void NRadEngine::NRadGame::CR14HackWaitForPowerNode::Enter(const ::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData &) {}

void NRadEngine::NRadGame::CR14HackWaitForPowerNode::Exit(const ::NRadEngine::NRadGame::SR14HackWaitForPowerNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HackWaitForPowerNode::Update(const SR14HackWaitForPowerNodeData &data) {
    CncaGameSpace::MT *gamespace;
    SActor actor;
    if (!Actor(data.actor, gamespace, actor)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14HackWaitForPowerNode couldn't find actor %s", data.actor.String()); } while (0);
        return 0;
    }
    CR14PowerCS::MT *powercs = ComponentSystemMT<CR14PowerCS>();
    SCompactPoolHandle hpower = powercs->Component(actor, data.powercomponent);
    if (powercs->IsComponentValid(hpower)) {
        const float power = powercs->Power(hpower, 1);
        if (data.greaterthan && power > data.power)
            return 0;
        else if (!data.greaterthan && power < data.power)
            return 0;
    }
    return 1;
}
}}
