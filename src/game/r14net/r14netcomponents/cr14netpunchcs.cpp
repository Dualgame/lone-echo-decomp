#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "components/cactorlodcs.h"
#include "containers/ccompactpool.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/ccapsule.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include <float.h>
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame { namespace R14MP { SR14MPSettings &Settings(); } } }
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kPauseGSName = RAD_SYM("mnu_master_mp_ingame");
}}

namespace NRadEngine {
namespace NRadGame {
int CR14NetPunchCS::InitNetPunchCSCI(SR14NetPunchCI &ci, const SR14NetPunchCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netpunchcs.cpp", 0x40, RAD_SYM("RAD:DATA ERROR"), "Couldn't find input component on actor %s!", gamespace->ActorName(compid.actor).String());
    const CTableXT<SInputActionData> &inputs = cd.inputs;
    ci.input.compsys->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    ci.inputs[0].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeA"), RAD_SYM("RightPunchSchemeA")));
    ci.inputs[1].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeB"), RAD_SYM("RightPunchSchemeB")));
    ci.inputs[2].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Top"), RAD_SYM("RightPunchSchemeC_Top")));
    ci.inputs[2].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Bottom"), RAD_SYM("RightPunchSchemeC_Bottom")));
    ci.inputs[3].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Top"), RAD_SYM("RightPunchSchemeC_Top")));
    ci.inputs[3].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Bottom"), RAD_SYM("RightPunchSchemeC_Bottom")));
    ci.inputs[3].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeD_Face1"), RAD_SYM("RightPunchSchemeD_Face1")));
    ci.inputs[4].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Top"), RAD_SYM("RightPunchSchemeC_Top")));
    ci.inputs[4].Grow(SR14PunchInputMapping(RAD_SYM("LeftPunchSchemeC_Bottom"), RAD_SYM("RightPunchSchemeC_Bottom")));
    ci.useandscheme[0] = 1;
    ci.useandscheme[1] = 1;
    ci.useandscheme[2] = 1;
    ci.useandscheme[3] = 1;
    ci.useandscheme[4] = 0;
    for (unsigned __int64 i = 0; i < inputs.Used(); ++i) {
        for (unsigned __int64 schemeidx = 0; schemeidx < 5; ++schemeidx) {
            for (unsigned __int64 j = 0; j < ci.inputs[schemeidx].Used(); ++j) {
                for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
                    if (inputs[i].action == ci.inputs[schemeidx][j].name[armidx])
                        ci.inputs[schemeidx][j].binding[armidx] = i;
                }
            }
        }
    }
    ci.heldlastframe[0] = 0;
    ci.heldlastframe[1] = 0;
    ci.blocking = 0;
    ci.lefthandblocking = 0;
    ci.righthandblocking = 0;
    ci.headblocking = 0;
    ci.blockattemptfailed = 0;
    ci.maximumblocktime = 0.0f;
    ci.blockcooldowntimer = 0.0f;
    ci.blockpunchcooldowntimer = 0.0f;
    ci.blockedpunchcooldowntimer = 0.0f;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14NetPunchCS::CanPunch(SCompactPoolHandle hcomp) const
{
    const CncaGameSpace::MT *pausegs = gamespace->GameSpaceMT(kPauseGSName);
    if (pausegs && pausegs->Enabled())
        return 0;
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const CSymbol64 varname = CSymbol64::Append(net.UserId().ToSymbol(), "_punch_disabled", 1);
    if (net.Flag(varname))
        return 0;
    const SR14NetPunchCI &ci = components.Get(hcomp);
    if (ci.blockedpunchcooldowntimer > 4.76837158e-07f || ci.blockpunchcooldowntimer > 4.76837158e-07f)
        return 0;
    CLocalComponentHandle<CR14NetPunchableCS> hpunchable;
    hpunchable.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    unsigned int stunned = 0;
    const SR14MPSettings &settings = R14MP::Settings();
    float timestunned = settings.gun.stunlength;
    if (hpunchable.Valid()) {
        const CR14NetPunchableCS::MT *punchablecs = hpunchable.ComponentSystem<CR14NetPunchableCS>();
        stunned = punchablecs->Stunned(hpunchable.Component());
        timestunned = punchablecs->TimeStunned(hpunchable.Component());
    }
    return !(stunned && timestunned > settings.punchstuntimingwindow);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchCS::PunchPlayers(SR14NetPunchCI &ci, SCompactPoolHandle hcomp, EArm arm, const CRay &r, float radius, float dmg)
{
    if (!CanPunch(hcomp))
        return;
    CR14NetPunchableCS::MT *punchablecs = gamespace->FindComponentSystemMT<CR14NetPunchableCS>();
    ci.hitfuture[arm] = punchablecs->DeferredPunchNearbyPlayer(arm, CCapsule(r.origin, r.origin + r.dir, radius));
}
}
}

namespace NRadEngine { namespace NRadGame { namespace R14MP { SR14MPSettings &Settings(); } } }

namespace NRadEngine { namespace NRadGame {

unsigned int CR14NetPunchCS::InputDown(SCompactPoolHandle handle, EArm arm) const
{
    const SR14NetPunchCI &ci = components.Get(handle);
    if (HoldingObjectThatDisablesPunch(static_cast<CR14PlayerNavCS::MT *>(playernav.compsys), playernav.Component(), arm))
        return 0;
    if (!CanPunch(handle))
        return 0;

    const SR14MPSettings &settings = R14MP::Settings();
    unsigned __int64 idx = settings.punchschemeidx;
    unsigned int held = ci.useandscheme[idx];
    for (unsigned __int64 j = 0; j < ci.inputs[idx].Used(); ++j)
    {
        unsigned int inputdown = inputcs->Digital(ci.input.Component(), (unsigned __int64)this, ci.inputs[idx][j].binding[arm], nullptr) > 0;
        if (ci.useandscheme[idx])
            held = held && inputdown;
        else
            held = held || inputdown;
    }
    return held;
}

}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14NetPunchCS::HoldingObjectThatDisablesPunch(const CR14PlayerNavCS::MT *navcs, SCompactPoolHandle playerhandle, EArm arm) const
{
    if (!navcs->IsHoldingAnyObject(playerhandle, arm))
        return 0;
    if (R14MP::Settings().flags.False(SR14MPSettings::eCanPunchWithDisc))
        return 1;
    CComponentHandle<CR14TouchInteractCS> touchhandle = navcs->HoldableObject(playerhandle, arm);
    if (!touchhandle.Valid())
        return 1;
    CR14TouchInteractCS::MT *touchcs = touchhandle.ComponentSystem<CR14TouchInteractCS>();
    return !touchcs->CanPlayerMoveObject(touchhandle.Component());
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14NetPunchCS::CR14NetPunchCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetPunchCS::~CR14NetPunchCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14NetPunchCS::Initialize()
{
    inputcs = gamespace->GetST()->FindComponentSystem<CInputCS>()->GetMT();
    if (!inputcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netpunchcs.cpp", 0xea, RAD_SYM("RAD:CODE ERROR"), "CInputCS not found in game space during Initialize");
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netpunchcs.cpp", 0xee, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14NetPunchCS::InitNetPunchCSCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetPunchCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchCS::Disconnect(CR14NetGameMT &net, const SR14NetUserId &userid)
{
    const CSymbol64 varname = CSymbol64::Append(userid.ToSymbol(), "_punch_disabled", 1);
    net.RemoveVar(varname);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchCS::Update()
{
    if (!components.numenabled)
        return;
    CR14PlayerNavCS::MT *navcs = playernav.ComponentSystem<CR14PlayerNavCS>();
    const float dt = GameSpaceClock()->TimeDelta();
    SR14MPSettings settings(R14MP::Settings());
    const SR14MPGunSettings &gunsettings = settings.gun;
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(compidx);
        SR14NetPunchCI &ci = components.entries[compidx];
        SComponentID compid = components.owners[compidx];
        CR14NetPunchableCS::EPunchResult lastpunchresult[2];
        lastpunchresult[0] = ci.hitfuture[0].Ready() ? ci.hitfuture[0].Get() : CR14NetPunchableCS::ePunchResultMiss;
        lastpunchresult[1] = ci.hitfuture[1].Ready() ? ci.hitfuture[1].Get() : CR14NetPunchableCS::ePunchResultMiss;
        ci.blockedpunchcooldowntimer = CMath::Max(0.0f, ci.blockedpunchcooldowntimer - dt);
        if (lastpunchresult[0] == CR14NetPunchableCS::ePunchResultBlocked || lastpunchresult[1] == CR14NetPunchableCS::ePunchResultBlocked)
            ci.blockedpunchcooldowntimer = settings.blockedpunchcooldowntime;
        if (lastpunchresult[0] == CR14NetPunchableCS::ePunchResultHit || lastpunchresult[1] == CR14NetPunchableCS::ePunchResultHit) {
            C3Vector v = navcs->Velocity(playernav.Component());
            C3Vector handvelocity(0.0f);
            if (lastpunchresult[0] == CR14NetPunchableCS::ePunchResultHit)
                handvelocity = navcs->HandVelWorld(playernav.Component(), eLeftArm, 0.02f, 0);
            else
                handvelocity = navcs->HandVelWorld(playernav.Component(), eRightArm, 0.02f, 0);
            C3Vector dir = v;
            if (v.Mag() > FLT_EPSILON) {
                dir.Normalize();
            } else {
                dir = handvelocity;
                if (dir.Mag() > FLT_EPSILON)
                    dir.Normalize();
                else
                    dir = navcs->FinalTransform(playernav.Component()).R().LeftMultUnitZ();
            }
            const float handmag = handvelocity.Mag();
            C3Vector handdir = handvelocity;
            if (handmag != 0.0f)
                handdir *= 1.0f / handmag;
            if (settings.flags.True(SR14MPSettings::eUsePunchSlowDownPercentage))
                v *= settings.punchslowdownpercentage;
            if (settings.flags.True(SR14MPSettings::eUsePunchSlowDownFixedAmount))
                v = v - dir * settings.punchslowdownfixedamt;
            if (settings.flags.True(SR14MPSettings::eUsePunchSlownPunchVelocity))
                v = v - dir * handmag * settings.punchslowdownpunchvelpercentage;
            if (settings.flags.True(SR14MPSettings::eUsePunchSlownPunchForce))
                v = v - handvelocity * settings.punchslowdownpunchforcepercentage;
            if (settings.flags.True(SR14MPSettings::eUseNewPunchForceSettings)) {
                if (handvelocity.Mag() > settings.punchslowdownclampmaxvelocity)
                    handvelocity = handdir * settings.punchslowdownclampmaxvelocity;
                const C3Vector veldiff = handvelocity - v;
                const float diffmag = veldiff.Mag();
                C3Vector diffdir = veldiff;
                if (diffmag != 0.0f)
                    diffdir = veldiff.Normalized();
                else
                    diffdir = dir;
                if (diffmag > settings.punchslowdownclampmaxpunchspeed)
                    handvelocity = v.Mag() * v + settings.punchslowdownclampmaxpunchspeed * diffdir;
                handvelocity = handdir * settings.punchslowdownpercentofpunchvelocity;
                const unsigned __int64 punchforcecount = settings.punchforces.Used();
                const float speed = CMath::Clamp(handvelocity.Mag(), 0.0f, (float)(punchforcecount - 1));
                const unsigned __int64 idx = (int)speed;
                const unsigned __int64 nextidx = idx + 1 == punchforcecount ? idx : idx + 1;
                const float remainder = speed - (float)idx;
                const float s1 = settings.punchforces[idx];
                const float s2 = settings.punchforces[nextidx];
                const float newspeed = CMath::Lerp(remainder, s1, s2);
                C3Vector forcedir(0.0f);
                if (settings.flags.True(SR14MPSettings::eNewPunchApplyForceInOppositeDir))
                    forcedir = handdir;
                else
                    forcedir = dir;
                v = v - forcedir * newspeed;
            }
            PH_VALIDATE(v);
            navcs->DeferredSetVelocity(playernav.Component(), v);
        }
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
            const EArm arm = (EArm)armidx;
            const unsigned int inputdown = InputDown(hcomp, arm);
            if (inputdown) {
                ci.timingwidow[armidx] -= dt;
                ci.timingwidow[armidx] = CMath::Max(0.0f, ci.timingwidow[armidx]);
            } else {
                ci.timingwidow[armidx] = settings.punchtimingwindow;
            }
        }
        const CncaGameSpace::MT *pausegs = gamespace->GameSpaceMT(kPauseGSName);
        const unsigned int canblock = !pausegs || !pausegs->Enabled();
        const unsigned int leftpunch = PunchHeld(hcomp, eLeftArm) && canblock;
        const unsigned int rightpunch = PunchHeld(hcomp, eRightArm) && canblock;
        SCompactPoolHandle hplayerpool = playernav.Component();
        if (leftpunch && !navcs->IsHoldingAnyObject(hplayerpool, eLeftArm)) {
            navcs->DeferredEnableFeature(hplayerpool, eR14PCFGrabLeft, eR14PDCCinematic, 0);
            navcs->DeferredForceReleaseHeldObject(hplayerpool, eLeftArm, 0);
        } else {
            navcs->DeferredEnableFeature(hplayerpool, eR14PCFGrabLeft, eR14PDCCinematic, 1);
        }
        if (rightpunch && !navcs->IsHoldingAnyObject(hplayerpool, eRightArm)) {
            navcs->DeferredEnableFeature(hplayerpool, eR14PCFGrabRight, eR14PDCCinematic, 0);
            navcs->DeferredForceReleaseHeldObject(hplayerpool, eRightArm, 0);
        } else {
            navcs->DeferredEnableFeature(hplayerpool, eR14PCFGrabRight, eR14PDCCinematic, 1);
        }
        const unsigned int wasblocking = ci.blocking;
        ci.blocking = 0;
        ci.lefthandblocking = 0;
        ci.righthandblocking = 0;
        ci.headblocking = 0;
        ci.blockattemptfailed = 0;
        unsigned int blockcooldownactive = 0;
        ci.blockcooldowntimer = CMath::Max(0.0f, ci.blockcooldowntimer - dt);
        ci.blockpunchcooldowntimer = CMath::Max(0.0f, ci.blockpunchcooldowntimer - dt);
        if (ci.blockcooldowntimer > 4.76837158e-07f && settings.blockcooldowntime > 4.76837158e-07f)
            blockcooldownactive = 1;
        if (wasblocking)
            ci.maximumblocktime += dt;
        unsigned int hitmaxblocktime = 0;
        if (wasblocking && settings.maximumblocktime < ci.maximumblocktime && settings.maximumblocktime > 4.76837158e-07f)
            hitmaxblocktime = 1;
        unsigned int blockinput = leftpunch && rightpunch;
        if (settings.flags.True(SR14MPSettings::eAllowOneHandedBlocking))
            blockinput = leftpunch || rightpunch;
        unsigned int blockkilledbycooldown = 0;
        if (!hitmaxblocktime && blockinput && settings.flags.True(SR14MPSettings::eUsePunchBlocking)) {
            CLocalComponentHandle<CR14BatteryPackCS> batteryhandle(gamespace, compid.actor, kEmptySymbol);
            CR14BatteryPackCS::MT *batterycs = batteryhandle.ComponentSystem<CR14BatteryPackCS>();
            float requiredpower = settings.blockingrequiredpower;
            const float drain = settings.blockingdrainrate * dt;
            if (wasblocking)
                requiredpower = drain;
            if (settings.flags.False(SR14MPSettings::eRequirePowerToBlock))
                requiredpower = 0.0f;
            if (batterycs && batterycs->TotalPower(batteryhandle.Component()) >= requiredpower) {
                CTransfQ playerxf(navcs->Transform(playernav.Component()));
                CTransfQ headtrans(navcs->FinalTransform(playernav.Component()));
                CTransfQ lefthandxf(navcs->FinalLeftHandTransform(playernav.Component(), 1));
                CTransfQ righthandxf(navcs->FinalRightHandTransform(playernav.Component(), 1));
                const float maxblockheaddistsq = settings.maxblockheaddist * settings.maxblockheaddist;
                const float leftdistsq = (headtrans.T() - lefthandxf.T()).SquaredMag();
                const float rightdistsq = (headtrans.T() - righthandxf.T()).SquaredMag();
                unsigned int blockenabled = 0;
                unsigned int leftblockenabled = 0;
                unsigned int rightblockenabled = 0;
                if (leftdistsq < maxblockheaddistsq && leftpunch) {
                    const C3Vector up = playerxf.R().LeftMultUnitY();
                    const float leftheight = (lefthandxf.T() - headtrans.T()).Dot(up);
                    const unsigned int inrange = leftheight < settings.maxblockhandheight && leftheight > settings.minblockhandheight;
                    if (inrange)
                        leftblockenabled = 1;
                }
                if (rightdistsq < maxblockheaddistsq && rightpunch) {
                    const C3Vector up = playerxf.R().LeftMultUnitY();
                    const float rightheight = (righthandxf.T() - headtrans.T()).Dot(up);
                    const unsigned int inrange = rightheight < settings.maxblockhandheight && rightheight > settings.minblockhandheight;
                    if (inrange || !rightpunch)
                        rightblockenabled = 1;
                }
                blockenabled = leftblockenabled && rightblockenabled;
                if (settings.flags.True(SR14MPSettings::eAllowOneHandedBlocking))
                    blockenabled = leftblockenabled || rightblockenabled;
                if (blockcooldownactive && blockenabled) {
                    blockenabled = 0;
                    blockkilledbycooldown = 1;
                }
                if (blockenabled) {
                    if (settings.flags.True(SR14MPSettings::ePositionalSphereBlocking)) {
                        ci.lefthandblocking = leftblockenabled;
                        ci.righthandblocking = rightblockenabled;
                        if (settings.flags.True(SR14MPSettings::eGesturePositionalHybrid)) {
                            ci.headblocking = leftblockenabled && rightblockenabled;
                            if (ci.headblocking) {
                                ci.lefthandblocking = 0;
                                ci.righthandblocking = 0;
                            }
                        } else {
                            ci.headblocking = 0;
                        }
                    } else {
                        ci.headblocking = 1;
                    }
                    if (batterycs && !wasblocking && settings.blockinstantcost > FLT_EPSILON)
                        batterycs->DeferredDrainBattery(batteryhandle.Component(), settings.blockinstantcost, 0);
                    if (batterycs && drain > FLT_EPSILON)
                        batterycs->DeferredDrainBattery(batteryhandle.Component(), drain, 0);
                    ci.blocking = 1;
                }
            }
        }
        if (!ci.blocking && wasblocking) {
            ci.blockcooldowntimer = settings.blockcooldowntime;
            ci.blockpunchcooldowntimer = settings.blockpunchcooldowntime;
        }
        if (!ci.blocking)
            ci.maximumblocktime = 0.0f;
        ci.blockattemptfailed = blockkilledbycooldown;
        CLocalComponentHandle<CR14NetPunchableCS> hpunchable;
        hpunchable.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
        if (hpunchable.Valid()) {
            CR14NetPunchableCS::MT *punchablecs = hpunchable.ComponentSystem<CR14NetPunchableCS>();
            punchablecs->DeferredSetHeadBlocking(hpunchable.Component(), ci.headblocking);
            punchablecs->DeferredSetLeftHandBlocking(hpunchable.Component(), ci.lefthandblocking);
            punchablecs->DeferredSetRightHandBlocking(hpunchable.Component(), ci.righthandblocking);
            punchablecs->DeferredSetBlockTime(hpunchable.Component(), ci.maximumblocktime);
        }
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
            const EArm arm = (EArm)armidx;
            if (lastpunchresult[arm] == CR14NetPunchableCS::ePunchResultHit || lastpunchresult[arm] == CR14NetPunchableCS::ePunchResultBlocked) {
                if (arm == eLeftArm)
                    EmitOnLeftPunchHit(hcomp);
                else
                    EmitOnRightPunchHit(hcomp);
            }
            CTransfQS handxf = navcs->FinalHandTransform(playernav.Component(), arm, 1);
            if (arm == eLeftArm && !HoldingObjectThatDisablesPunch(navcs, playernav.Component(), eLeftArm)) {
                if (PunchPressed(hcomp, eLeftArm))
                    EmitOnLeftPunchPressed(hcomp);
                if (PunchReleased(hcomp, eLeftArm))
                    EmitOnLeftPunchReleased(hcomp);
            } else if (arm == eRightArm && !HoldingObjectThatDisablesPunch(navcs, playernav.Component(), eRightArm)) {
                if (PunchPressed(hcomp, eRightArm))
                    EmitOnRightPunchPressed(hcomp);
                if (PunchReleased(hcomp, eRightArm))
                    EmitOnRightPunchReleased(hcomp);
            }
            ci.heldlastframe[armidx] = PunchHeld(hcomp, arm);
            ci.hitfuture[arm].Set(CR14NetPunchableCS::ePunchResultMiss);
            if ((arm == eLeftArm && !leftpunch) || (arm == eRightArm && !rightpunch))
                continue;
            unsigned int dopunch = 1;
            if (settings.flags.False(SR14MPSettings::eCanPunchWhileBlocking)) {
                if (settings.flags.False(SR14MPSettings::ePositionalSphereBlocking) || ci.headblocking)
                    dopunch = !ci.blocking;
                else
                    dopunch = arm == eLeftArm ? !ci.lefthandblocking : !ci.righthandblocking;
            }
            CRay r(handprev[armidx], handxf.T() - handprev[armidx]);
            const float v = r.dir.Mag() / dt;
            if (v > settings.punchspeedthreshold && dopunch)
                PunchPlayers(ci, hcomp, arm, r, settings.punchradius, gunsettings.dmg);
        }
    }
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
        const EArm arm = (EArm)armidx;
        CTransfQS handxf = navcs->FinalHandTransform(playernav.Component(), arm, 1);
        handprev[armidx] = handxf.T();
    }
}

unsigned int CR14NetPunchCS::PunchHeld(SCompactPoolHandle handle, EArm arm) const
{
    const SR14NetPunchCI &ci = components.Get(handle);
    return InputDown(handle, arm) && 0.0f == ci.timingwidow[arm];
}

unsigned int CR14NetPunchCS::PunchPressed(SCompactPoolHandle handle, EArm arm) const
{
    const SR14NetPunchCI &ci = components.Get(handle);
    return PunchHeld(handle, arm) && !ci.heldlastframe[arm];
}

unsigned int CR14NetPunchCS::PunchReleased(SCompactPoolHandle handle, EArm arm) const
{
    const SR14NetPunchCI &ci = components.Get(handle);
    return !PunchHeld(handle, arm) && ci.heldlastframe[arm];
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPunchCS::HeadBlocking(SCompactPoolHandle handle) const { return components.Get(handle).headblocking; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPunchCS::LeftHandBlocking(SCompactPoolHandle handle) const { return components.Get(handle).lefthandblocking; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPunchCS::RightHandBlocking(SCompactPoolHandle handle) const { return components.Get(handle).righthandblocking; }
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14NetPunchCS::BlockCooldownActive(SCompactPoolHandle handle) const
{
    const SR14NetPunchCI &ci = components.Get(handle);
    return ci.blockcooldowntimer > 4.76837158e-07f && R14MP::Settings().blockcooldowntime > 4.76837158e-07f;
}

float CR14NetPunchCS::BlockCooldownProgressPercent(SCompactPoolHandle handle) const
{
    SR14MPSettings settings = R14MP::Settings();
    if (!BlockCooldownActive(handle))
        return 1.0f;
    const SR14NetPunchCI &ci = components.Get(handle);
    float percent = (settings.blockcooldowntime - ci.blockcooldowntimer) / settings.blockcooldowntime;
    return CMath::Clamp<float>(percent, 0.0f, 1.0f);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPunchCS::BlockAttemptFailed(SCompactPoolHandle handle) const { return components.Get(handle).blockattemptfailed; }
}}

NRadEngine::NRadGame::SR14NetPunchCD::SProperties::SProperties() {}
