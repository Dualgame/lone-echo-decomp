#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/numerics/cmath.h"
#include "game/r14/r14components/r14scriptnodes/cr14batterytransfernode.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14BatteryTransferNode::CR14BatteryTransferNode() {}
void NRadEngine::NRadGame::CR14BatteryTransferNode::Enter(const ::NRadEngine::NRadGame::SR14BatteryTransferNodeData &) {}

void NRadEngine::NRadGame::CR14BatteryTransferNode::Exit(const ::NRadEngine::NRadGame::SR14BatteryTransferNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14BatteryTransferNode::Update(const SR14BatteryTransferNodeData &data) {
    if (data.transferrate == 0.0f)
        return 0;
    CComponentHandle<CR14PowerCS> hpower;
    CComponentHandle<CR14BatteryPackCS> hbattery;
    ComponentHandle(hpower, data.actorname, data.componentname);
    ComponentHandle(hbattery, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hpower.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14BatteryTransfer couldn't find power component %s for actor %s",
                                data.componentname.String(), data.actorname.String());
        } while (0);
        return 0;
    }
    if (!hbattery.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14BatteryTransfer couldn't find a battery component on actor %s",
                                CR14Utils::kActorIDPlayer.String());
        } while (0);
        return 0;
    }
    const float dt = DeltaTime();
    CR14BatteryPackCS::MT *batterycs = hbattery.ComponentSystem<CR14BatteryPackCS>();
    if (data.transferrate > 0.0f)
        batterycs->DeferredDrainSource(hbattery.Component(), hpower, dt, CMath::Abs(data.transferrate));
    else
        batterycs->DeferredChargeSource(hbattery.Component(), hpower, dt, CMath::Abs(data.transferrate));
    return 0;
}
}}
