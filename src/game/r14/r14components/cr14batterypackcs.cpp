#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "numerics/cmath.h"
#include "game/r14/r14components/cr14powercs.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "nodes/ccameranode.h"
#include "engine/libs/game/cncagame.h"
#include "game/cncagame.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14BatteryPackCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(power);
    s.Copy(overchargepower);
    s.Copy(recoveramt);
    s.Copy(rechargedelay);
    return 0;
}
int CR14BatteryPackCS::InitBatteryPackCI(SR14BatteryPackCI &ci, const SR14BatteryPackCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.power = cd.maxpower;
    ci.overchargepower = 0.0f;
    ci.recoveramt = 0.0f;
    ci.rechargedelay = 0.0f;
    ci.hpower.Find(gamespace, compid.actor, kOverchargeComponentName);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BatteryPackCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14BatteryPackCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryPackCS::UpdateRegen(SR14BatteryPackCI &ci, float dt) {
    ci.rechargedelay = CMath::Max(ci.rechargedelay - dt, 0.0f);
    if (ci.rechargedelay > 0.0f)
        return;
    const SR14BatteryPackCD::SProperties &props = (*datatable)[ci.dataidx];
    float amount = CMath::Min(dt * props.rechargerate, ci.recoveramt);
    ci.power = CMath::Min(ci.power + amount, props.maxpower);
    ci.recoveramt -= amount;
    ci.overchargepower = CMath::Max(ci.overchargepower - props.overchargedecayrate * dt, 0.0f);
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14BatteryPackCS::RemovePower(SR14BatteryPackCI &ci, float amount)
{
    ci.power -= amount;
    float remainder = CMath::Min(ci.power, 0.0f) * -1.0f;
    ci.power = CMath::Max(ci.power, 0.0f);
    return remainder;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BatteryPackCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0)
        erval = InitializeComponentsFromData(datatable, components, &CR14BatteryPackCS::InitBatteryPackCI, 0);
    return erval;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BatteryPackCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryPackCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BatteryPackCI &ci = components.entries[i];
        float overcharge = ci.overchargepower;
        UpdateRegen(ci, dt);
        if (overcharge != ci.overchargepower)
            UpdatePowerField(ci);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryPackCS::SetPower(SCompactPoolHandle h, float power, unsigned int increment) {
    SR14BatteryPackCI &ci = components.Get(h);
    const SR14BatteryPackCD::SProperties &props = (*datatable)[ci.dataidx];
    if (increment)
    {
        float poweravailable = CMath::Clamp(TotalPower(ci) + power, 0.0f, props.maxpower + props.overchargemaxpower);
        ci.power = CMath::Min(poweravailable, props.maxpower);
        poweravailable -= ci.power;
        ci.overchargepower = CMath::Min(poweravailable, props.maxpower);
    }
    else
    {
        ci.power = CMath::Min(power, props.maxpower);
        ci.recoveramt = props.maxpower;
        ci.overchargepower = 0.0f;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14BatteryPackCS::DrainBattery(SCompactPoolHandle h, float power, unsigned int exactamountonly)
{
    SR14BatteryPackCI &ci = components.Get(h);
    const SR14BatteryPackCD::SProperties &props = (*datatable)[ci.dataidx];
    ci.rechargedelay = props.rechargedelay;
    float poweravailable = TotalPower(ci);
    if (CMath::FuzzyCmpEQ(poweravailable, 0.0f, 4.76837158e-07f))
        return 0;
    if (power > poweravailable && exactamountonly)
        return 0;
    power = CMath::Min(power, poweravailable);
    float powerdrained = CMath::Min(ci.overchargepower, power);
    ci.overchargepower -= powerdrained;
    power -= powerdrained;
    if (power > 0.0f) {
        powerdrained = power - RemovePower(ci, power);
        ci.recoveramt += powerdrained * props.powerdrainrecoverpct;
    }
    return 1;
}
}}

namespace NRadEngine {
void NRadGame::CR14BatteryPackCS::DrainSource(::NRadEngine::SCompactPoolHandle h, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> powersource, float dt, float transferspeedpct)
{
    ::NRadEngine::NRadGame::SR14BatteryPackCI &battery = components.Get(h);
    const ::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties &props = (*datatable)[battery.dataidx];
    ::NRadEngine::NRadGame::CR14PowerCS::MT *powercs = powersource.ComponentSystem<::NRadEngine::NRadGame::CR14PowerCS>();

    float transferrate = props.powertransferrate * dt * transferspeedpct;
    float powerdrained = ::NRadEngine::CMath::Min(::NRadEngine::CMath::Max(0.0f, props.maxpower - battery.power + props.overchargemaxpower - battery.overchargepower), transferrate);

    ::NRadEngine::SCompactPoolHandle hpower = powersource.comp;
    if (powersource.transerable) {
        ::NRadEngine::NRadGame::CR14PowerCS::MT *cur = powersource.ComponentSystem<::NRadEngine::NRadGame::CR14PowerCS>();
        if (cur) {
            ::NRadEngine::SActorGUID guid = powersource.game->CurrentActorGUID(::NRadEngine::SActorGUID(powersource.gamespace, powersource.actor));
            hpower = cur->Component(guid.actor, powersource.compname);
        }
    }
    powerdrained = powercs->Drain(hpower, powerdrained);

    if (::NRadEngine::CMath::FuzzyCmpGT(powerdrained, 0.001f, 4.76837158203125e-07f)) {
        battery.power += powerdrained;
        powerdrained = ::NRadEngine::CMath::Max(battery.power - props.maxpower, 0.0f);
        battery.power = ::NRadEngine::CMath::Min(props.maxpower, battery.power);
        battery.recoveramt = ::NRadEngine::CMath::Max(battery.recoveramt - powerdrained, 0.0f);
    }
    if (::NRadEngine::CMath::FuzzyCmpGT(powerdrained, 0.001f, 4.76837158203125e-07f)) {
        battery.overchargepower += powerdrained;
        battery.overchargepower = ::NRadEngine::CMath::Min(props.overchargemaxpower, battery.overchargepower);
    }
}
}

namespace NRadEngine { namespace NRadGame {

void CR14BatteryPackCS::ChargeSource(SCompactPoolHandle h, CComponentHandle<CR14PowerCS> powersource, float dt, float transferspeedpct)
{
    SR14BatteryPackCI &ci = components.Get(h);
    SR14BatteryPackCD::SProperties &props = (*datatable)[ci.dataidx];
    ci.rechargedelay = props.rechargedelay;

    CR14PowerCS::MT *powercs = powersource.ComponentSystem<CR14PowerCS>();

    float transferrate = props.powertransferrate * dt * transferspeedpct;

    SCompactPoolHandle powerhandle = powersource.comp;
    if (powersource.transerable) {
        CR14PowerCS::MT *cs = powersource.ComponentSystem<CR14PowerCS>();
        if (cs) {
            SActorGUID guid(powersource.gamespace, powersource.actor);
            SActorGUID current = powersource.game->CurrentActorGUID(guid);
            powerhandle = cs->Component(current.actor, powersource.compname);
        }
    }

    float amount = CMath::Min(powercs->PowerNeeded(powerhandle), transferrate);
    if (DrainBattery(h, amount, 1)) {
        SCompactPoolHandle chargehandle = powersource.comp;
        if (powersource.transerable) {
            CR14PowerCS::MT *cs = powersource.ComponentSystem<CR14PowerCS>();
            if (cs) {
                SActorGUID guid(powersource.gamespace, powersource.actor);
                SActorGUID current = powersource.game->CurrentActorGUID(guid);
                chargehandle = cs->Component(current.actor, powersource.compname);
            }
        }
        powercs->Charge(chargehandle, amount);
    }
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryPackCS::OverrideTweaks(float maxpower, float overchargemaxpower, float rechargerate, float rechargedelay)
{
    for (unsigned __int64 i = 0, used = datatable->Used(); i < used; ++i) {
        SR14BatteryPackCD::SProperties &props = (*datatable)[i];
        props.maxpower = maxpower;
        props.overchargemaxpower = overchargemaxpower;
        props.rechargerate = rechargerate;
        props.rechargedelay = rechargedelay;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BatteryPackCS::GlobalOverrideTweaks(CncaGameSpace::MT *gs, float maxpower, float overchargemaxpower, float rechargerate, float rechargedelay)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<MT *> comps(mparms);
    gs->GlobalFindComponentSystemMT<CR14BatteryPackCS>(&comps);
    for (unsigned __int64 i = 0, used = comps.Used(); i < used; ++i)
        comps[i]->OverrideTweaks(maxpower, overchargemaxpower, rechargerate, rechargedelay);
}
}}
