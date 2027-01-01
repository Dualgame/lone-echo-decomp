#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "numerics/c3vector.h"
#include "containers/ccompactpool.h"
#include "game/cgamesavestream.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "components/scomponentid.h"
#include <stddef.h>
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitCutterToolCI {
public:
    ::NRadEngine::CModelCS * mcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitCutterToolCI) == 8, "sizeof NRadEngine::NRadGame::SInitCutterToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitCutterToolCI, mcs) == 0, "offsetof NRadEngine::NRadGame::SInitCutterToolCI::mcs");
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14game/cr14game.h"
#include <float.h>
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/physics/cphzone.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"

namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kCutterFireStart = RAD_SYM("CutterFireStart");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kCutterFireStop = RAD_SYM("CutterFireStop");
}}
namespace NRadEngine {
extern const float kCutGuideBeamWidth;
namespace NRadGame {
SR14CutterToolCI::SR14CutterToolCI()
    : laserdir(0.0f), worldtransform(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f)), playertransform(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f)), flags(0), cutray(C3Vector(0.0f), C3Vector(0.0f)),
      heatdelay(0.0f), convergence(0.0f), state(0), beamlength(0.0f), guidesize(kCutGuideBeamWidth), toolreflt(C3Vector(0.0f), CQuaternion(), 1.0f), toolrefrt(C3Vector(0.0f), CQuaternion(), 1.0f)
{
}
}}

namespace NRadEngine {
namespace NRadGame {
int SR14CutterToolCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle h)
{
    s.Copy(laserdir);
    s.Copy(worldtransform);
    s.Copy(playertransform);
    s.Copy(flags);
    s.Copy(cutray);
    s.Copy(heatdelay);
    s.Copy(convergence);
    s.Copy(state);
    s.Copy(beamlength);
    s.Copy(guidesize);
    s.Copy(guidebeams);
    s.Copy(activearm);
    s.Copy(toolreflt);
    s.Copy(toolrefrt);
    return 0;
}
}
}

namespace NRadEngine {
extern const float kCutGuideBeam1OffsetX;
extern const float kCutGuideBeam1OffsetY;
extern const float kCutGuideBeam2OffsetX;
extern const float kCutGuideBeam2OffsetY;
extern const float kCutGuideBeam3OffsetX;
extern const float kCutGuideBeam3OffsetY;
extern const float kCutGuideBeam4OffsetX;
extern const float kCutGuideBeam4OffsetY;
extern const unsigned __int64 kCutGuideBeam1Enabled;
extern const unsigned __int64 kCutGuideBeam2Enabled;
extern const unsigned __int64 kCutGuideBeam3Enabled;
extern const unsigned __int64 kCutGuideBeam4Enabled;
namespace NRadGame {
int CR14CutterToolCS::InitCutterCI(SR14CutterToolCI& ci, const SR14CutterToolCD::SResource& cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void* context)
{
    const SncaComponentData::SLookupData& lookup = cd.lookuptable[dataidx];
    SInitCutterToolCI* init = (SInitCutterToolCI*)context;
    ci.SetPrevCutterOn(0);
    ci.SetPrevButtonHeld(1);
    ci.activearm = 0xffffffff;
    ci.shakeid.Set((unsigned __int64)-1);
    ci.dataidx = dataidx;
    ci.flags.SetFlags(0, 0);
    ci.activestate.resources.Set(eToolResourceRightArm);
    if (!CGlobal<CR14Game>(nullptr)->UseTouchControls())
        ci.activestate.resources.Set(eToolResourceRightAnalog);
    ci.activestate.cihandle.Set(GetMT(), comphandle);

    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    ci.battery.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hplayer.Find(gamespace, compid.actor, kEmptySymbol);
    ci.rumble.Find(gamespace, compid.actor, kEmptySymbol);

    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14cuttertoolcs.cpp", 0xb2, RAD_SYM("RAD:DATA ERROR"), "Invalid input component on actor %s!", gamespace->ActorName(lookup.actorid).String());
    if (!ci.hplayer.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14cuttertoolcs.cpp", 0xb6, RAD_SYM("RAD:DATA ERROR"), "Invalid PlayerNav component on actor %s!", gamespace->ActorName(lookup.actorid).String());

    const CTableXT<SInputActionData>& inputs = cd.inputtable[dataidx];
    ci.input.ComponentSystem<CInputCS>()->GetST()->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    ci.inputs.cut = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Cut")));
    ci.inputs.cutleft = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("CutLeft")));
    ci.inputs.cutx = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("CutPosX")));
    ci.inputs.cuty = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("CutPosY")));

    ci.guidebeams[0].position = C3Vector(kCutGuideBeam1OffsetX, kCutGuideBeam1OffsetY, 0.0f);
    ci.guidebeams[1].position = C3Vector(kCutGuideBeam2OffsetX, kCutGuideBeam2OffsetY, 0.0f);
    ci.guidebeams[2].position = C3Vector(kCutGuideBeam3OffsetX, kCutGuideBeam3OffsetY, 0.0f);
    ci.guidebeams[3].position = C3Vector(kCutGuideBeam4OffsetX, kCutGuideBeam4OffsetY, 0.0f);
    ci.guidebeams[0].enabled = kCutGuideBeam1Enabled == 1;
    ci.guidebeams[1].enabled = kCutGuideBeam2Enabled == 1;
    ci.guidebeams[2].enabled = kCutGuideBeam3Enabled == 1;
    ci.guidebeams[3].enabled = kCutGuideBeam4Enabled == 1;

    unsigned __int64 refidx;
    {
        const SR14CutterToolCD::SArmJointData& leftarm = cd.leftarmtable[dataidx];
        ci.toolmodellt.Set(init->mcs->GetMT(), init->mcs->Component(compid.actor, leftarm.toolmodelcomp));
        refidx = init->mcs->RefPointIndex(ci.toolmodellt.Component(), leftarm.toolrefpoint);
        if (refidx == (unsigned __int64)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14cuttertoolcs.cpp", 0xd3, RAD_SYM("RAD:DATA ERROR"), "Could not find refpoint %s on actor %s in model comp %s", leftarm.toolrefpoint.String(), gamespace->ActorDisplayName(compid.actor), leftarm.toolmodelcomp.String());
        ci.toolreflt = init->mcs->RefPoint(ci.toolmodellt.Component(), refidx)->trans;
    }
    {
        const SR14CutterToolCD::SArmJointData& rightarm = cd.rightarmtable[dataidx];
        ci.toolmodelrt.Set(init->mcs->GetMT(), init->mcs->Component(compid.actor, rightarm.toolmodelcomp));
        refidx = init->mcs->RefPointIndex(ci.toolmodelrt.Component(), rightarm.toolrefpoint);
        if (refidx == (unsigned __int64)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14cuttertoolcs.cpp", 0xdf, RAD_SYM("RAD:DATA ERROR"), "Could not find refpoint %s on actor %s in model comp %s", rightarm.toolrefpoint.String(), gamespace->ActorDisplayName(compid.actor), rightarm.toolmodelcomp.String());
        ci.toolrefrt = init->mcs->RefPoint(ci.toolmodelrt.Component(), refidx)->trans;
    }

    RAD_RETURN_ON_ERROR(InitializeToolData(comphandle, eCutter, CR14CutterToolInactiveState::ID(), &ci.inactivestate, CR14CutterToolActiveState::ID(), &ci.activestate));
    return 0;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kCutterDamagesBio;
namespace NRadGame {
static float kCuttingDistance = 1.0f;
void CR14CutterToolCS::FindCuttable(SR14CutterToolCI& ci)
{
    ci.prevtarget = ci.closesttarget;
    ci.closesttarget.Invalidate();

    CPhZone* zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
    RAD_ASSERT(zone != 0);
    SR14CutterToolCI::SCutTarget& target = ci.closesttarget;
    CTransfQ cutxf(ci.worldtransform.T(), ci.worldtransform.R(), 1.0f);
    ci.cutray = CRay(cutxf.T(), cutxf.R().LeftMultUnitZ());
    ci.cutray.dir *= kCuttingDistance;

    SPhQueryCollisionRequest hit(C3Vector(0.0f), C3Vector(0.0f));
    ci.cutray.To(hit.from, hit.to);
    hit.opts.dynamics = 1;
    hit.opts.statics = 1;
    hit.opts.statcomp = 0;
    hit.opts.effects = 0;
    zone->QueryCollisionParticle(hit);
    target.poc = hit.poc;

    float maxdistsqd = FLT_MAX;
    target.type = SR14CutterToolCI::SCutTarget::eNone;
    if (hit.hit != -1)
    {
        const CPhBody& body = zone->Body(hit.hit);
        maxdistsqd = (hit.poc - ci.cutray.origin).SquaredMag();
        if (CR14FutureCuttableCS::PhysicsBodyToCuttableBody(body, target.hfuture, target.body))
        {
            const CR14FutureCuttableCS::MT* fccs = target.hfuture.ComponentSystem<CR14FutureCuttableCS>();
            if (fccs->CanCut(target.hfuture.Component()))
                target.type = SR14CutterToolCI::SCutTarget::eFuture;
        }
        else
        {
            CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(&body);
            CComponentHandle<CSimpleFullBodyCS> hsfb = CSimpleFullBodyCS::ComponentFromBody(&body);
            target.hcyst.Find(hphysics, kEmptySymbol);
            target.hspore.Find(hsfb, kEmptySymbol);
            if (target.hspore.Valid() && kCutterDamagesBio)
                target.type = SR14CutterToolCI::SCutTarget::eSpore;
            else if (target.hcyst.Valid() && kCutterDamagesBio)
                target.type = SR14CutterToolCI::SCutTarget::eCyst;
            else
                target.type = SR14CutterToolCI::SCutTarget::eOtherActor;
        }
    }

    {
        CncaGameSpace::MT* hitgs;
        SMeshHit meshhit;
        SBVHHit bvhhit;
        CRay shooter = ci.cutray;
        if (gamespace->StaticRaycast(shooter, bvhhit, hitgs))
        {
            CTransfQ tolevel;
            if (hitgs)
                hitgs->ComputeWorldToLevel(tolevel);
            meshhit.phhitresult.colnml = bvhhit.n * tolevel;
            if (meshhit.phhitresult.colnml.SquaredMag() != 0.0f)
                meshhit.phhitresult.colnml.Normalize();
            meshhit.phhitresult.hit = 0;
            meshhit.bvhuserdata = bvhhit.userdata;
            meshhit.gamespace = hitgs ? hitgs->LevelName() : kEmptySymbol;
            meshhit.phhitresult.colpt = (shooter.origin + shooter.dir * bvhhit.t) * tolevel;
            target.hcreep = CR14CreepyBioCS::GetTarget(meshhit);
            if (bvhhit.t < kCuttingDistance && target.hcreep.Valid())
                target.type = SR14CutterToolCI::SCutTarget::eCreep;
        }
    }

    CMemParmsT<unsigned __int64> mparms(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14PlayerNavCS::MT*> playernavs(mparms);
    gamespace->GlobalFindComponentSystemMT<CR14PlayerNavCS>(&playernavs);
    float closestt = FLT_MAX;
    CComponentHandle<CR14PlayerNavCS> closestplayer;
    for (unsigned __int64 gsidx = 0; gsidx < playernavs.Used(); ++gsidx)
    {
        const CR14PlayerNavCS::MT* playernavcs = playernavs[gsidx];
        closestplayer = playernavcs->ClosestIntersect(ci.cutray, closestt);
    }
    if (closestplayer.Valid() && closestt * closestt * ci.cutray.dir.SquaredMag() < maxdistsqd)
    {
        target.type = SR14CutterToolCI::SCutTarget::ePlayer;
        target.poc = ci.cutray.origin + ci.cutray.dir * closestt;
    }
    ci.closesttarget.hitid = hit.hit;
    ci.cutray.dir = target.poc - ci.cutray.origin;
}
}}

namespace NRadEngine {
extern const float kCutSporeRampUpSpeed;
namespace NRadGame {
static float kCuttingPowerDrainRate;
static float kCutRampUpSpeed;
static float kCutRampDownSpeed;
static float kCutFadeDelay;
void CR14CutterToolCS::UpdateState(SCompactPoolHandle hcutterpool, float dt)
{
    SR14CutterToolCI& ci = cuttercis.Get(hcutterpool);
    const unsigned int targetacquired = AimingAtCuttable(hcutterpool) && ci.CutterOn();
    SComponentID compid = cis.Owner(hcutterpool);
    if (!ci.CutterOn())
    {
        if (ci.state != 0)
        {
            gamespace->SendComponentEvent(kCutterFireStop, compid.actor, compid.componentname);
            EmitFireStop(hcutterpool);
        }
        ci.convergence = 0.0f;
        ci.state = 0;
    }
    switch (ci.state)
    {
    case 0:
        if (targetacquired)
        {
            gamespace->SendComponentEvent(kCutterFireStart, compid.actor, compid.componentname);
            EmitFireStart(hcutterpool);
            ci.state = 1;
        }
        break;
    case 1:
        if (targetacquired)
        {
            if (ci.closesttarget.type & SR14CutterToolCI::SCutTarget::eSpore)
                ci.convergence += kCutSporeRampUpSpeed * dt;
            else
                ci.convergence += kCutRampUpSpeed * dt;
            if (CMath::FuzzyCmpGE(ci.convergence, 1.0f, 4.76837158e-07f))
            {
                ci.convergence = 1.0f;
                ci.state = 2;
            }
        }
        else
        {
            ci.heatdelay = kCutFadeDelay;
            ci.state = 3;
        }
        break;
    case 2:
        if (!targetacquired)
        {
            ci.heatdelay = kCutFadeDelay;
            ci.state = 3;
        }
        break;
    case 3:
        if (targetacquired)
        {
            ci.state = 1;
        }
        else
        {
            ci.heatdelay -= dt;
            if (CMath::FuzzyCmpLE(ci.heatdelay, 0.0f, 4.76837158e-07f))
            {
                ci.state = 4;
                gamespace->SendComponentEvent(kCutterFireStop, compid.actor, compid.componentname);
                EmitFireStop(hcutterpool);
            }
        }
        break;
    case 4:
        if (targetacquired)
        {
            ci.state = 1;
        }
        else
        {
            ci.convergence -= kCutRampDownSpeed * dt;
            if (CMath::FuzzyCmpLE(ci.convergence, 0.0f, 4.76837158e-07f))
            {
                ci.convergence = 0.0f;
                ci.state = 0;
            }
        }
        break;
    default:
        RAD_ASSERT(0);
        break;
    }
    if (targetacquired)
        ci.beamlength = ci.cutray.dir.Mag();
    else if (ci.state != 3)
        ci.beamlength = ci.cutray.dir.Mag();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14CutterToolCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(CR14ToolAbilityCS::SaveLoadInternal(s));
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, cuttercis));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14CutterToolCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid)
{
    int erval = CR14ToolAbilityCS::SaveLoadComponentInternal(s, compid);
    if (erval)
        return erval;
    return SaveLoadComponentInstance(s, cuttercis, compid);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14CutterToolCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentDisabled(hcomp);
    SR14CutterToolCI &ci = cuttercis.Get(hcomp);
    if (ci.shakeid.Ready())
        ci.rumble.ComponentSystem<CR14RumbleCS>()->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.data);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14CutterToolCS::CR14CutterToolCS(const CComponentSystemInit &init) : CR14ToolAbilityCS(init), battery(nullptr), data(nullptr) {} CR14CutterToolCS::~CR14CutterToolCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14CutterToolCS::Initialize()
{
    RAD_CHECK_RETURN(CR14ToolAbilityCS::Initialize());
    if (!CGlobal<CR14Game>(nullptr)->UseTouchControls())
        laseroffset = C3Vector(-0.2f, -0.3f, -0.1f);
    else
        laseroffset = C3Vector(0.05f, -0.03f, 0.0f);
    RAD_ASSERT(kCuttingDistance <= 80.0f);
    SInitCutterToolCI init;
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    RAD_CHECK_RETURN(InitializeBufferFromData(data, cis, cuttercis, &CR14CutterToolCS::InitCutterCI, &init));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14CutterToolCS::InitUI() {}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CutterToolCS::Active(SCompactPoolHandle h) const
{
    SR14ToolAbilityCI& ci = cis.Get(h);
    return ci.sm.cur == ci.sm.FindState(CR14CutterToolActiveState::ID());
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14CutterToolActiveState::Enter()
{
    CR14CutterToolCS *cuttertoolcs = cihandle.ComponentSystem<CR14CutterToolCS>();
    SR14CutterToolCI &ci = cuttertoolcs->cuttercis.Get(cihandle.Component());
    SComponentID compid = cuttertoolcs->cis.Owner(cihandle.Component());
    CncaGameSpace::MT *ctcsgamespace = cuttertoolcs->GameSpaceMT();
    ci.SetToolActive(1);
    ci.SetCutterOn(0);
    if (CGlobal<CR14Game>(0)->UseTouchControls()) {
        ci.worldtransform = cuttertoolcs->CutterTipTransform(ci);
    } else {
        ci.worldtransform = ci.hplayer.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(ci.hplayer.Component());
        C3Vector laseroffset(-0.2f, -0.3f, -0.1f);
        ci.worldtransform.OffsetT(laseroffset * ci.worldtransform.r);
    }
    ci.laserdir = ci.worldtransform.r.LeftMultUnitZ();
    ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_equip"), compid.actor, compid.componentname);
    cuttertoolcs->EmitEquipped(cihandle.Component());
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14CutterToolActiveState::Exit()
{
    CR14CutterToolCS *cuttertoolcs = cihandle.ComponentSystem<CR14CutterToolCS>();
    SR14CutterToolCI &ci = cuttertoolcs->cuttercis.Get(cihandle.Component());
    SComponentID compid = cuttertoolcs->cis.Owner(cihandle.Component());
    CncaGameSpace::MT *ctcsgamespace = cuttertoolcs->GameSpaceMT();
    if (ci.PrevCutterOn()) {
        if (ci.prevtarget.hcreep.Valid() && ci.PrevButtonHeld())
            ci.prevtarget.hcreep.ComponentSystem<CR14CreepyBioCS>()->DeferredCut(ci.prevtarget.hcreep.Component(), 0);
        ci.SetPrevCutterOn(0);
        ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_beam_stop"), compid.actor, compid.componentname);
        cuttertoolcs->EmitFireStop(cihandle.Component());
        if (ci.shakeid.Ready())
            ci.rumble.ComponentSystem<CR14RumbleCS>()->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
    }
    ci.SetCutterOn(0);
    ci.SetToolActive(0);
    ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_unequip"), compid.actor, compid.componentname);
    cuttertoolcs->EmitUnequipped(cihandle.Component());
}
}
}

namespace NRadEngine {
extern const float kCuttingStickSpeed;
extern const float kCuttingMaxAimAngle;
extern const float kCuttingDPS;
extern const unsigned __int64 kCuttingApplyImpulse;
namespace NRadGame {
void CR14CutterToolActiveState::Update(float dt)
{
    CR14CutterToolCS *cuttertoolcs = cihandle.ComponentSystem<CR14CutterToolCS>()->GetST();
    SR14CutterToolCI &ci = cuttertoolcs->cuttercis.Get(cihandle.Component());
    const SComponentID compid = cuttertoolcs->cis.Owner(cihandle.Component());
    CncaGameSpace::MT *ctcsgamespace = cuttertoolcs->GameSpaceMT();
    CR14RumbleCS::MT *rcs = ci.rumble.ComponentSystem<CR14RumbleCS>();
    CInputCS::MT *inputcs = ci.input.ComponentSystem<CInputCS>();
    unsigned __int64 context = (unsigned __int64)cuttertoolcs;
    CR14PlayerNavCS::MT *playernavcs = ci.hplayer.ComponentSystem<CR14PlayerNavCS>();
    const SCompactPoolHandle hplayernavpool = ci.hplayer.Component();
    ci.playertransform = playernavcs->FinalTransform(hplayernavpool);

    unsigned int leftarm = ci.activearm == 0;
    unsigned __int64 cutinput = leftarm ? ci.inputs.cutleft : ci.inputs.cut;
    unsigned int cut = playernavcs->FeatureEnabled(hplayernavpool, eR14PCFAll) && inputcs->Digital(ci.input.Component(), context, cutinput, nullptr) > 0;
    unsigned int usetouch = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    ci.SetCutterOn(cut);
    if (inputcs->Pressed(ci.input.Component(), context, cutinput, nullptr))
    {
        ctcsgamespace->SendComponentEvent(RAD_SYM("CutterPressed"), compid.actor, compid.componentname);
        cuttertoolcs->EmitPressed(cihandle.Component());
        ci.SetButtonHeld(1);
    }
    else if (inputcs->Released(ci.input.Component(), context, cutinput, nullptr))
    {
        ctcsgamespace->SendComponentEvent(RAD_SYM("CutterReleased"), compid.actor, compid.componentname);
        cuttertoolcs->EmitReleased(cihandle.Component());
        ci.SetButtonHeld(0);
    }

    if (usetouch)
    {
        ci.worldtransform = cuttertoolcs->CutterTipTransform(ci);
        ci.laserdir = ci.worldtransform.Q().LeftMultUnitZ();
    }
    else
    {
        float rotspeedyaw = inputcs->Analog(ci.input.Component(), context, ci.inputs.cutx, nullptr) * 0.0174532924f * dt * kCuttingStickSpeed;
        float rotspeedpitch = inputcs->Analog(ci.input.Component(), context, ci.inputs.cuty, nullptr) * 0.0174532924f * dt * kCuttingStickSpeed;
        CTransfQS vrfinal = ci.playertransform;
        C34Matrix view(vrfinal);
        const C3Vector playerright = view.Row0();
        const C3Vector playerup = view.Row1();
        CQuaternion yaw(true);
        CQuaternion pitch(true);
        if (rotspeedyaw != 0.0f)
        {
            yaw.FromAngleAxis(-rotspeedyaw, playerup);
            ci.laserdir = ci.laserdir * yaw;
        }
        if (rotspeedpitch != 0.0f)
        {
            pitch.FromAngleAxis(rotspeedpitch, -playerright);
            ci.laserdir = ci.laserdir * pitch;
        }
        C3Vector invlaser = ci.laserdir * ci.playertransform.Q().Inverse();
        CQuaternion tempquat(true);
        float maxaim = CMath::Clamp(kCuttingMaxAimAngle, 0.0f, 80.0f);
        float anglerads = maxaim * 0.0174532924f;
        tempquat.FromEulerAngles(-anglerads, anglerads, 0.0f);
        const C3Vector aimmin = C3Vector::unitz * tempquat;
        tempquat.FromEulerAngles(anglerads, -anglerads, 0.0f);
        const C3Vector aimmax = C3Vector::unitz * tempquat;
        invlaser = C3Vector::Clamp(invlaser, aimmin, aimmax);
        ci.laserdir = invlaser * ci.playertransform.Q();
        ci.worldtransform = CTransfQS(ci.playertransform.T() + cuttertoolcs->LaserOffset() * ci.playertransform.Q(), CQuaternion(C3Vector::unitz, ci.laserdir.Normalized()), C3Vector(1.0f));
    }

    cuttertoolcs->FindCuttable(ci);
    if (ci.CutterOn())
    {
        CR14BatteryPackCS::MT *batterycs = ci.battery.ComponentSystem<CR14BatteryPackCS>();
        const SCompactPoolHandle batterycomp = ci.battery.Component();
        float drainamt = dt * kCuttingPowerDrainRate;
        unsigned int batteryfail = CMath::FuzzyCmpGT(drainamt, 0.0f, 4.76837158e-07f) && ci.battery.Valid() && batterycs->TotalPower(batterycomp) <= drainamt;
        if (batteryfail || (ci.prevtarget.hcreep.Valid() && ci.prevtarget.hcreep != ci.closesttarget.hcreep))
            ci.prevtarget.hcreep.ComponentSystem<CR14CreepyBioCS>()->DeferredCut(ci.prevtarget.hcreep.Component(), 0);
        if (batteryfail)
        {
            ci.SetCutterOn(0);
            if (ci.PrevCutterOn())
            {
                ci.SetPrevCutterOn(0);
                ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_beam_stop"), compid.actor, compid.componentname);
                cuttertoolcs->EmitFireStop(cihandle.Component());
                if (ci.shakeid.Ready())
                    rcs->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
            }
            if (!ci.PrevCutterOn() && !ci.PrevButtonHeld())
            {
                ci.SetPrevButtonHeld(1);
                ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_no_power"), compid.actor, compid.componentname);
                cuttertoolcs->EmitNoPower(cihandle.Component());
            }
        }
        else
        {
            if (CMath::FuzzyCmpGT(drainamt, 0.0f, 4.76837158e-07f))
                batterycs->DeferredDrainBattery(batterycomp, drainamt, 0);
            if (!ci.PrevCutterOn())
            {
                ci.SetPrevCutterOn(1);
                ci.SetPrevButtonHeld(1);
                ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_beam_start"), compid.actor, compid.componentname);
                cuttertoolcs->EmitFireStart(cihandle.Component());
                SR14RumbleData sdata;
                if (leftarm)
                    sdata.lefttouchmotor.amplitude = cuttertoolcs->data->shakeamptable[ci.dataidx];
                else
                    sdata.righttouchmotor.amplitude = cuttertoolcs->data->shakeamptable[ci.dataidx];
                ci.shakeid = rcs->DeferredShake(ci.rumble.Component(), sdata);
            }
            if (ci.state == 2)
            {
                ci.cutray.dir = ci.closesttarget.poc - ci.cutray.origin;
                SR14CutterToolCI::SCutTarget &target = ci.closesttarget;
                if (target.type == SR14CutterToolCI::SCutTarget::eFuture)
                {
                    CR14FutureCuttableCS::MT *cuttablecs = target.hfuture.ComponentSystem<CR14FutureCuttableCS>();
                    const SCompactPoolHandle hcuttablepool = target.hfuture.Component();
                    cuttablecs->ApplyDamage(hcuttablepool, target.body, kCuttingDPS * dt, target.poc);
                }
                else if (target.type == SR14CutterToolCI::SCutTarget::ePlayer)
                {
                }
                else if (target.type == SR14CutterToolCI::SCutTarget::eSpore)
                    target.hspore.ComponentSystem<CR14BioSporeCS>()->DeferredDestroyBioSpore(target.hspore.Component(), CR14BioSporeCS::eDeathByCutter, 1);
                else if (target.type == SR14CutterToolCI::SCutTarget::eCyst)
                    target.hcyst.ComponentSystem<CR14SpaceballCS>()->DeferredDamage(target.hcyst.Component());
                else if (target.type == SR14CutterToolCI::SCutTarget::eCreep)
                    target.hcreep.ComponentSystem<CR14CreepyBioCS>()->DeferredCut(target.hcreep.Component(), 1);
            }
            else if (kCuttingApplyImpulse && ci.state == 0)
            {
                const CPhBody *body = cuttertoolcs->GameSpaceMT()->ResolveBody(ci.closesttarget.hitid);
                CComponentHandle<CPhysicsCS> target = CPhysicsCS::ComponentFromBody(body);
                if (target.Valid())
                {
                    const SR14CutterToolCD::SRuntimeData &runtimedata = cuttertoolcs->data->runtimedatatable[ci.dataidx];
                    CPhysicsCS::MT *pcs = target.ComponentSystem<CPhysicsCS>();
                    pcs->DeferredApplyRigidImpulse(target.Component(), ci.closesttarget.poc, ci.cutray.dir * runtimedata.impulsemagnitude * dt);
                }
            }
        }
    }
    else
    {
        if (ci.prevtarget.hcreep.Valid() && ci.PrevButtonHeld())
            ci.prevtarget.hcreep.ComponentSystem<CR14CreepyBioCS>()->DeferredCut(ci.prevtarget.hcreep.Component(), 0);
        ci.SetPrevButtonHeld(0);
        if (ci.PrevCutterOn())
        {
            ci.SetPrevCutterOn(0);
            ctcsgamespace->SendComponentEvent(RAD_SYM("event_sound_cutter_beam_stop"), compid.actor, compid.componentname);
            cuttertoolcs->EmitFireStop(cihandle.Component());
            if (ci.shakeid.Ready())
                rcs->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
        }
    }
    cuttertoolcs->UpdateState(cihandle.Component(), dt);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14CutterToolActiveState::UpdateShutdownState(SToolResourceSet)
{
    sm->SwitchToState(CR14CutterToolInactiveState::ID());
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQS CR14CutterToolCS::CutterTipTransform(const SR14CutterToolCI &ci) const
{
    CTransfQS tip;
    if (CGlobal<CR14Game>(0)->UseTouchControls()) {
        const CModelCS::MT *model = ci.toolmodellt.ComponentSystem<CModelCS>();
        if (ci.activearm == 0) {
            tip = CTransfQS(model->ComputeLocalToWorldTransfQ(ci.toolmodellt.Component()));
            tip.Prepend(CTransfQS(ci.toolreflt));
        } else {
            tip = CTransfQS(model->ComputeLocalToWorldTransfQ(ci.toolmodelrt.Component()));
            tip.Prepend(CTransfQS(ci.toolrefrt));
        }
        return tip;
    }
    return ci.worldtransform;
}
}
}

namespace NRadEngine {
namespace NRadGame {
float CR14CutterToolCS::BeamRange(SCompactPoolHandle hpool) const
{
    return cuttercis.Get(hpool).beamlength / kCuttingDistance;
}
}
}

namespace NRadEngine {
namespace NRadGame {

C3Vector CR14CutterToolCS::HitPos(SCompactPoolHandle hpool) const {
    const SR14CutterToolCI & ci = cuttercis.Get(hpool);
    const float range = cuttercis.Get(hpool).beamlength / kCuttingDistance;
    return ci.cutray.origin + ci.cutray.dir.Normalized() * kCuttingDistance * range;
}

}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14CutterToolCS::AimingAtActor(SCompactPoolHandle hpool, CSymbol64 actorname, CncaGameSpace::MT *gs) const
{
    CComponentHandle<CPhysicsCS> hphysics;
    hphysics.Find(gs, actorname, kEmptySymbol);
    if (!hphysics.Valid())
        return 0;
    CncaGameSpace::MT *targetgs = hphysics.GamespaceMT();
    if (!targetgs)
        return 0;
    SActorGUID guid(targetgs->LevelName(), hphysics.Actor());
    if (!guid.Valid())
        return 0;
    return AimingAtActor(hpool, guid);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CutterToolCS::AimingAtActor(SCompactPoolHandle cihandle, SActorGUID actor) const
{
    SR14CutterToolCI& ci = cuttercis.Get(cihandle);
    CncaGameSpace::MT* gs = gamespace->GameMT()->GameSpaceMT(actor.gamespace);
    CComponentHandle<CPhysicsCS> phcomp;
    phcomp.Find(gs, actor, kEmptySymbol);
    if (!phcomp.Valid())
        return 0;
    CPhysicsCS::MT* phcs = phcomp.ComponentSystem<CPhysicsCS>();
    if (!phcs)
        return 0;
    const CTable<CPhTarget>* bodies = phcs->Bodies(phcomp.Component());
    if (!bodies)
        return 0;
    for (unsigned __int64 idx = 0; idx < bodies->Used(); ++idx)
    {
        CPhId id = (*bodies)[idx].Id();
        if (ci.closesttarget.hitid == id)
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14CutterToolCS::FiringAtActor(SCompactPoolHandle hpool, CSymbol64 actorname, CncaGameSpace::MT *gs) const
{
    CComponentHandle<CPhysicsCS> hphysics;
    hphysics.Find(gs, actorname, kEmptySymbol);
    if (!hphysics.Valid())
        return 0;
    CncaGameSpace::MT *targetgs = hphysics.GamespaceMT();
    if (!targetgs)
        return 0;
    SActorGUID guid(targetgs->LevelName(), hphysics.Actor());
    if (!guid.Valid())
        return 0;
    return FiringAtActor(hpool, guid);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CutterToolCS::FiringAtActor(SCompactPoolHandle cihandle, SActorGUID actor) const
{
    SR14CutterToolCI& ci = cuttercis.Get(cihandle);
    if (ci.flags.False(4))
        return 0;
    CncaGameSpace::MT* gs = gamespace->GameMT()->GameSpaceMT(actor.gamespace);
    CComponentHandle<CPhysicsCS> phcomp;
    phcomp.Find(gs, actor, kEmptySymbol);
    if (!phcomp.Valid())
        return 0;
    CPhysicsCS::MT* phcs = phcomp.ComponentSystem<CPhysicsCS>();
    if (!phcs)
        return 0;
    const CTable<CPhTarget>* bodies = phcs->Bodies(phcomp.Component());
    if (!bodies)
        return 0;
    for (unsigned __int64 idx = 0; idx < bodies->Used(); ++idx)
    {
        CPhId id = (*bodies)[idx].Id();
        if (ci.closesttarget.hitid == id)
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine { extern const float kCuttingDistanceConfig, kCuttingPowerDrainRateConfig, kCutRampUpSpeedConfig, kCutRampDownSpeedConfig, kCutFadeDelayConfig; extern const unsigned __int64 kEnableDbgCutterRenderingConfig; }
namespace NRadEngine { namespace NRadGame { static unsigned int kEnableDbgCutterRendering; }}
namespace NRadEngine { namespace NRadGame {
void CR14CutterToolCS::InitializeTweaks() {
    kCuttingDistance = kCuttingDistanceConfig;
    kCuttingPowerDrainRate = kCuttingPowerDrainRateConfig;
    kCutRampUpSpeed = kCutRampUpSpeedConfig;
    kCutRampDownSpeed = kCutRampDownSpeedConfig;
    kCutFadeDelay = kCutFadeDelayConfig;
    kEnableDbgCutterRendering = (unsigned int)kEnableDbgCutterRenderingConfig || !CGlobal<CR14Game>(nullptr)->UseTouchControls();
}
}}
