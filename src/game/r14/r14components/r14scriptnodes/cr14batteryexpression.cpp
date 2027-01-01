#include "game/r14/r14components/r14scriptnodes/cr14batteryexpression.h"
#include "components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "logging/writelog.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14BatteryExpression::CR14BatteryExpression() : actorname(::NRadEngine::CSymbol64((__int64)-1)), componentname(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryExpression::operator()(SOutput &output, SScriptThread &context) const
{
    CComponentHandle<CR14BatteryPackCS> hbattery;
    SComponentNodeUtils::ComponentHandle(context, hbattery, actorname, componentname);
    if (hbattery.Valid()) {
        if (!SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol))
            return;
        CR14BatteryPackCS::MT *bpcs = hbattery.ComponentSystem<CR14BatteryPackCS>();
        output.power = bpcs->Power(hbattery.Component());
        output.maxpower = bpcs->MaxPower(hbattery.Component());
        output.overchargepower = bpcs->Overcharge(hbattery.Component());
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14BatteryExpression couldn't find actor '%s' with component '%s'", actorname.String(), componentname.String()); } while (0);
    }
}
}}
