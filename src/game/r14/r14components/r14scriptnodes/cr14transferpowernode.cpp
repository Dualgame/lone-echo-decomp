#include "game/r14/r14components/r14scriptnodes/cr14transferpowernode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cmathutil.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14TransferPowerNode::CR14TransferPowerNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14TransferPowerNode::Enter(const SR14TransferPowerNodeData &data) {
    ComponentHandle(hsource, data.sourceactor, data.sourcecomponent);
    ComponentHandle(htarget, data.targetactor, data.targetcomponent);
}
}}

void NRadEngine::NRadGame::CR14TransferPowerNode::Exit(const ::NRadEngine::NRadGame::SR14TransferPowerNodeData &) {}
namespace NRadEngine {
unsigned int NRadGame::CR14TransferPowerNode::Update(const SR14TransferPowerNodeData &data) {
    if (!hsource.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14TransferPowerNode couldn't find power on source actor %s", data.sourceactor.String()); } while (0);
        return 0;
    }
    if (!htarget.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14TransferPowerNode couldn't find power on target actor %s", data.targetactor.String()); } while (0);
        return 0;
    }
    float dt = DeltaTime();
    float amount = data.discrete ? data.amount : data.amount * dt;
    CR14PowerCS::MT *sourcecs = hsource.ComponentSystem<CR14PowerCS>();
    CR14PowerCS::MT *targetcs = htarget.ComponentSystem<CR14PowerCS>();
    float sourcepower = sourcecs->Power(hsource.Component(), 1);
    float needed = targetcs->PowerNeeded(htarget.Component());
    amount = CMath::Clamp(amount, 0.0f, needed);
    amount = CMath::Clamp(amount, 0.0f, sourcepower);
    if (amount > 0.0f) {
        sourcecs->Drain(hsource.Component(), amount);
        targetcs->Charge(htarget.Component(), amount);
    }
    return 0;
}
}
