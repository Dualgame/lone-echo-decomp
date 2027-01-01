#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHoloJunctionInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHoloJunctionInteractCI) == 24, "sizeof NRadEngine::NRadGame::SInitHoloJunctionInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloJunctionInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitHoloJunctionInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloJunctionInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitHoloJunctionInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloJunctionInteractCI, tcs) == 16, "offsetof NRadEngine::NRadGame::SInitHoloJunctionInteractCI::tcs");

#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/cmodelcs.h"
#include "components/canimationcs.h"
#include "engine/libs/numerics/cquaternion.h"

namespace NRadEngine {
extern const float kHoloJunctionInteractConeAngle;
extern const unsigned __int64 kHoloJunctionInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHoloResetEvent = RAD_SYM("HoloReset");
static const CSymbol64 kHoloCompleteEvent = RAD_SYM("HoloComplete");
static const CSymbol64 kHoloTargetSelectedEvent = RAD_SYM("HoloTargetSelected");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}
namespace NRadEngine {
namespace NRadGame {
int SR14HoloJunctionInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CR14HoloJunctionInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14HoloJunctionInteractCI &ci = components.Get(h);
    if (active == ci.flags.True(eHologramActive))
        return;
    CSymbol64 eventname = kEmptySymbol;
    if (active)
    {
        CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
        tics->ForceWarpPhysics(ci.touchinteract);
        eventname = kHoloActivateEvent;
    }
    else
    {
        eventname = kHoloDeactivateEvent;
    }
    const unsigned short idx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[idx];
    gamespace->SendComponentEvent(eventname, compid.actor, compid.componentname);
    ci.flags.SetTo(eHologramActive, active);
}
}}
namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HoloJunctionInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos, const SR14HoloJunctionInteractCD::SRuntimeData &cd) const
{
    C3Vector fwd = curori.LeftMultUnitZ();
    float handlezdist = handpos.Dot(fwd);
    float initzdist = initpos.Dot(fwd);
    float zdiff = handlezdist - initzdist;
    if (zdiff <= -cd.maxzoffset || zdiff > cd.maxzoffset)
        return 1;
    C3Vector left = curori.LeftMultUnitX();
    C3Vector up = curori.LeftMultUnitY();
    C2Vector handxy(handpos.Dot(left), handpos.Dot(up));
    C2Vector initxy(initpos.Dot(left), initpos.Dot(up));
    const C2Vector diffxy = handxy - initxy;
    if (diffxy.SquaredMag() > cd.interactradius * cd.interactradius)
        return 1;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::SetActiveTarget(SCompactPoolHandle h, unsigned __int64 target)
{
    SR14HoloJunctionInteractCI &ci = components.Get(h);
    ci.curtarget = ci.targets.Used();
    ci.activetarget = target;
    const unsigned short idx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[idx];
    gamespace->SendComponentEvent(kHoloTargetSelectedEvent, compid.actor, compid.componentname);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::Complete(SCompactPoolHandle h)
{
    SR14HoloJunctionInteractCI &ci = components.Get(h);
    ci.curtarget = ci.activetarget;
    ci.activetarget = ci.targets.Used();
    ci.flags.Set(eComplete);
    const unsigned short idx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[idx];
    gamespace->SendComponentEvent(kHoloCompleteEvent, compid.actor, compid.componentname);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    RAD_ASSERT(IsComponentValid(hcomponent));
    SetHologramActive(hcomponent, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloJunctionInteractCS::InitHoloJunctionInteractCI(SR14HoloJunctionInteractCI &ci, const SR14HoloJunctionInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitHoloJunctionInteractCI *init = (SInitHoloJunctionInteractCI *)context;
    ci.dataidx = dataidx;
    ci.curtarget = (unsigned __int64)-1;
    ci.activetarget = (unsigned __int64)-1;
    ci.flags = 0;
    ci.touchinteract = init->tics->Component(compid.actor, kEmptySymbol);
    if (!init->tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 180, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init->iocs->Component(compid.actor, kEmptySymbol);
    if (!init->iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 186, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    const SR14HoloJunctionInteractCD::SInitData &id = cd.initdatatable[dataidx];
    init->iocs->SetOutput(ci.interactoutput, (float)id.defaulttarget);
    ci.curtarget = id.defaulttarget;
    ci.transform = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 197, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    SActor sphereactor;
    if (!gamespace->LocalActor(id.sphereactor.NodeID(), sphereactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 204, RAD_SYM("RAD:DATA ERROR"), "Invalid sphere actor %s specified on holo junction actor %s", id.sphereactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    SCompactPoolHandle sth = init->tcs->Component(sphereactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(sth))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 210, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(sphereactor));
    ci.initialspheretrans = init->tcs->LocalTransform(sth);
    ci.initialspheretransinverse = ci.initialspheretrans.Inverse();
    ci.localinittrans = init->tcs->LocalTransform(ci.transform);
    ci.localinittrans.Append(ci.initialspheretransinverse);
    const unsigned __int64 n = id.baseactors.Used();
    ci.bases.Setup(CMemParmsT<unsigned __int64>(n, 0, mspace), 0);
    ci.bases.SetUsed(n);
    const unsigned __int64 m = id.targetactors.Used();
    ci.targets.Setup(CMemParmsT<unsigned __int64>(m, 0, mspace), 0);
    ci.targets.SetUsed(m);
    const unsigned __int64 p = id.cableactors.Used();
    ci.cables.Setup(CMemParmsT<unsigned __int64>(p, 0, mspace), 0);
    ci.cables.SetUsed(p);
    for (unsigned __int64 i = 0; i < n + m + p; i++)
    {
        SR14HoloJunctionActor &act = i < n ? ci.bases[i] : (i < m + n ? ci.targets[i - n] : ci.cables[i - n - m]);
        const CncaConnection &conn = i < n ? id.baseactors[i] : (i < m + n ? id.targetactors[i - n] : id.cableactors[i - n - m]);
        SActor actor;
        if (!gamespace->LocalActor(conn.NodeID(), actor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 244, RAD_SYM("RAD:DATA ERROR"), "Invalid actor %s specified on holo junction actor %s", conn.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
        act.trans = init->tcs->Component(actor, kEmptySymbol);
        if (!init->tcs->IsComponentValid(act.trans))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 250, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(actor));
        act.roll = 0.0f;
        act.localinittrans = init->tcs->LocalTransform(act.trans);
        act.localinittrans.Append(ci.initialspheretransinverse);
    }
    CLocalComponentHandle<CPhysicsCS> phys;
    phys = init->tics->Physics(ci.touchinteract);
    phys.ComponentSystem<CPhysicsCS>()->GetST()->EnableIntegration(phys.Component(), 0);
    init->tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloJunctionInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloJunctionInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloJunctionInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 295, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitHoloJunctionInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 303, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holojunctioninteractcs.cpp", 305, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    erval = InitializeComponentsFromData(data, components, &CR14HoloJunctionInteractCS::InitHoloJunctionInteractCI, &init);
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SR14TouchInteractUtils::BindSinglePressFace3Input(inputhandle, (unsigned __int64)this);
    return 0;
}
}
}
namespace NRadEngine {
namespace NRadGame {
int CR14HoloJunctionInteractCS::RemoveReferences()
{
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloJunctionInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloJunctionInteractCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SR14HoloJunctionInteractCI &ci = components.Get(hcomp);
    s.Copy(ci.flags);
    s.Copy(ci.curtarget);
    s.Copy(ci.activetarget);
    if (s.Loading())
    {
        ci.flags.Set(eHologramActive);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::Reset(SCompactPoolHandle h)
{
    SR14HoloJunctionInteractCI &ci = components.Get(h);
    ci.flags.Clear(2, 0);
    SComponentID compid = components.Owner(h);
    gamespace->SendComponentEvent(kHoloResetEvent, compid.actor, compid.componentname);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloJunctionInteractCS::UpdateAfterPlayer()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14InteractOutputCS::MT *iocs = gamespace->FindComponentSystemMT<CR14InteractOutputCS>();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playernav.Component();
    CTransfQ wrighthandtrans(playercs->FinalRightHandTransform(hplayernavpool, 1));
    CTransfQ wlefthandtrans(playercs->FinalLeftHandTransform(hplayernavpool, 1));
    CTransfQ wfinaltrans(playercs->FinalTransform(hplayernavpool));
    CTransfQ wplayertrans(playercs->Transform(hplayernavpool));
    CTransfQ righthandtrans, lefthandtrans, finaltrans, playertrans;
    float coneangle = kHoloJunctionInteractConeAngle * 0.0174532924f;
    float dt = GameSpaceClock()->TimeDelta();

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14HoloJunctionInteractCI &ci = components.entries[i];
        const SR14HoloJunctionInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

        CTransfQ worldtoparent = tcs->ComputeWorldToParentTransfQ(ci.transform);
        righthandtrans = CTransfQ::Combine(wrighthandtrans, worldtoparent);
        lefthandtrans = CTransfQ::Combine(wlefthandtrans, worldtoparent);
        finaltrans = CTransfQ::Combine(wfinaltrans, worldtoparent);
        playertrans = CTransfQ::Combine(wplayertrans, worldtoparent);

        float newoutput = 0.0f;
        CTransfQS closesthandtrans;
        float closestdistsq = 3.402823466e+38f;
        CTransfQ curtrans = tcs->LocalTransform(ci.transform);
        C3Vector interactpos = curtrans.T();
        for (unsigned __int64 j = 0; j < 2; j++)
        {
            CTransfQS handtrans(j == 0 ? lefthandtrans : righthandtrans);
            float distsq = (handtrans.T() - interactpos).SquaredMag();
            if (distsq < closestdistsq)
            {
                closestdistsq = distsq;
                closesthandtrans = handtrans;
            }
        }
        unsigned int activatehologram = closestdistsq < cd.activateradius * cd.activateradius;
        unsigned int deactivatehologram = closestdistsq > cd.deactivateradius * cd.deactivateradius;
        SCompactPoolHandle ih = components.HandleFromCompactIndex(i);
        const unsigned short idx = components.GetEntryIndex(ih);
        SComponentID compid = components.owners[idx];
        if (activatehologram)
            SetHologramActive(ih, 1);
        else if (deactivatehologram)
            SetHologramActive(ih, 0);

        unsigned int held = tics->Held(ci.touchinteract);
        if (ci.flags.True(eHologramActive))
        {
            unsigned int activatepressed = SR14TouchInteractUtils::Input0Pressed(inputhandle, (unsigned __int64)this, finaltrans, interactpos);
            if (activatepressed)
            {
                ci.activetarget = ci.curtarget + 1;
                if (ci.activetarget > ci.targets.Last())
                    ci.activetarget = 0;
                Complete(ih);
            }
            const C3Vector &initpos = ci.initialspheretrans.T();
            const CQuaternion &initrot = ci.initialspheretrans.R();
            CQuaternion orientation = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloJunctionInteractBillboardStyle, finaltrans, playertrans, initpos, initrot, coneangle);
            CTransfQ billboardtrans(initpos, orientation);
            CTransfQ maintrans;
            if (ci.flags.True(eComplete))
            {
                maintrans = ci.localinittrans;
                maintrans.Append(billboardtrans);
                tcs->DeferredSetLocalTransform(ci.transform, maintrans);
                CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                if (held)
                {
                    EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                }
                if (tics->Enabled(ci.touchinteract, eEnableComponent))
                    tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
            }
            else if (!held)
            {
                if (ci.flags.True(eWasHeld))
                {
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    ci.flags.Clear(eWasHeld);
                }
                maintrans = ci.localinittrans;
                if (ValidActiveTarget(ci))
                    maintrans = ci.targets[ci.activetarget].localinittrans;
                maintrans.Append(billboardtrans);
                tcs->DeferredSetLocalTransform(ci.transform, maintrans);
                CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                if (ValidActiveTarget(ci))
                    tcs->DeferredSetLocalTransform(ci.targets[ci.activetarget].trans, maintrans);
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), maintrans.R(), initpos, cd);
                if (outofrange)
                {
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
                else if (!tics->Enabled(ci.touchinteract, eEnableComponent))
                {
                    tics->DeferredEnableComponent(ci.touchinteract, eEnableComponent);
                }
            }
            else
            {
                if (ci.flags.False(eWasHeld))
                {
                    gamespace->SendComponentEvent(kHoloGrabbedEvent, compid.actor, compid.componentname);
                    ci.flags.Set(eWasHeld);
                }
                tics->MoveToGrabbingHand(ci.touchinteract);
                EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
                CTransfQ whand = grabbingarm == eLeftArm ? wlefthandtrans : wrighthandtrans;
                C3Vector handpos = CTransfQ::Combine(whand, tics->ComputeWorldToParentTransfQ(ci.touchinteract)).T();
                CQuaternion handleori = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloJunctionInteractBillboardStyle, finaltrans, playertrans, handpos, initrot, coneangle);
                maintrans.T() = handpos;
                maintrans.R() = handleori;
                const CQuaternion &mainori = maintrans.R();
                for (unsigned __int64 j = 0; j < ci.targets.Used(); j++)
                {
                    if (j == ci.curtarget || j == ci.activetarget)
                        continue;
                    CTransfQ targettrans = ci.targets[j].localinittrans;
                    targettrans.Append(billboardtrans);
                    float distsqr = (handpos - targettrans.T()).SquaredMag();
                    if (distsqr < cd.distancethreshold * cd.distancethreshold)
                    {
                        SetActiveTarget(ih, j);
                        break;
                    }
                }
                if (ValidActiveTarget(ci))
                {
                    CTransfQ basetrans = ci.bases[0].localinittrans;
                    basetrans.Append(billboardtrans);
                    float distsqr = (handpos - basetrans.T()).SquaredMag();
                    if (distsqr < cd.distancethreshold * cd.distancethreshold)
                        Complete(ih);
                }
                unsigned int outofrange = CalcOutOfRange(handpos, mainori, initpos, cd);
                if (outofrange)
                {
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
                else if (!tics->Enabled(ci.touchinteract, eEnableComponent))
                {
                    tics->DeferredEnableComponent(ci.touchinteract, eEnableComponent);
                }
                tcs->DeferredSetLocalRotation(ci.transform, mainori);
            }
            newoutput = (float)ci.curtarget;
            for (unsigned __int64 j = 0; j < ci.targets.Used(); j++)
            {
                if (j == ci.activetarget || j == ci.curtarget)
                    continue;
                SR14HoloJunctionActor &ring = ci.targets[j];
                CTransfQ targettrans = ring.localinittrans;
                targettrans.Append(billboardtrans);
                targettrans.R() *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                tcs->DeferredSetLocalTransform(ring.trans, targettrans);
            }
            if (ValidActiveTarget(ci))
            {
                SR14HoloJunctionActor &ring = ci.targets[ci.activetarget];
                ring.roll = CMath::Wrap(ring.roll + dt * cd.ringrotationspeed, 0.0f, 6.28318548f);
                maintrans.R() *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                tcs->DeferredSetLocalTransform(ring.trans, maintrans);
            }
            if (ValidCurTarget(ci))
            {
                SR14HoloJunctionActor &ring = ci.targets[ci.curtarget];
                ring.roll = CMath::Wrap(ring.roll + dt * cd.ringrotationspeed, 0.0f, 6.28318548f);
                CTransfQ trans = ci.bases[0].localinittrans;
                trans.Append(billboardtrans);
                trans.R() *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                tcs->DeferredSetLocalTransform(ring.trans, trans);
            }
            float sign = -1.0f;
            for (unsigned __int64 j = 0; j < ci.bases.Used(); j++)
            {
                SR14HoloJunctionActor &ring = ci.bases[j];
                ring.roll = CMath::Wrap(ring.roll + dt * cd.ringrotationspeed * sign, 0.0f, 6.28318548f);
                sign *= -1.0f;
                CTransfQ basetrans = ring.localinittrans;
                basetrans.Append(billboardtrans);
                basetrans.R() *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                tcs->DeferredSetLocalTransform(ring.trans, basetrans);
            }
            for (unsigned __int64 j = 0; j < ci.cables.Used(); j++)
            {
                SR14HoloJunctionActor &act = ci.cables[j];
                CTransfQ trans = act.localinittrans;
                trans.Append(billboardtrans);
                tcs->DeferredSetLocalTransform(act.trans, trans);
            }
            iocs->SetOutput(ci.interactoutput, newoutput);
        }
        else
        {
            if (held)
            {
                if (tics->GrabbedByArm(ci.touchinteract, eLeftArm))
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, eLeftArm, 0);
                if (tics->GrabbedByArm(ci.touchinteract, eRightArm))
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, eRightArm, 0);
            }
            if (tics->Enabled(ci.touchinteract, eEnableComponent))
                tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
        }
    }
}
}}
