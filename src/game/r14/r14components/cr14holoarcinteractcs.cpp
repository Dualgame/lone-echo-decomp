#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "essentials/callocator.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/animation/blenderutils.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/cncagamespace.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHoloArcInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::CAnimationCS * acs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHoloArcInteractCI) == 32, "sizeof NRadEngine::NRadGame::SInitHoloArcInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloArcInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitHoloArcInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloArcInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitHoloArcInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloArcInteractCI, tcs) == 16, "offsetof NRadEngine::NRadGame::SInitHoloArcInteractCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloArcInteractCI, acs) == 24, "offsetof NRadEngine::NRadGame::SInitHoloArcInteractCI::acs");
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine {
extern const float kHoloArcInteractConeAngle;
extern const unsigned __int64 kHoloArcInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHoloRadSphereActivateEvent = RAD_SYM("HoloRadSphereActivate");
static const CSymbol64 kHoloRadSphereDeactivateEvent = RAD_SYM("HoloRadSphereDeactivate");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}

namespace NRadEngine {
namespace NRadGame {
int SR14HoloArcInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    if (s.Loading())
        graboffset.Invalidate();
    return static_cast<CR14HoloArcInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}
namespace NRadEngine { namespace NRadGame {

void CR14HoloArcInteractCS::SendHoloEvent(SCompactPoolHandle h, CSymbol64 eventname)
{
    const unsigned short idx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[idx];
    gamespace->SendComponentEvent(eventname, compid.actor, compid.componentname);
}
void CR14HoloArcInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14HoloArcInteractCI &ci = components.Get(h);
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
    SendHoloEvent(h, eventname);
    ci.flags.SetTo(eHologramActive, active);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HoloArcInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos,
                                                   const SR14HoloArcInteractCD::SRuntimeData &cd, unsigned int &canprogress) const
{
    canprogress = 0;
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
    float distsq = (handxy - initxy).SquaredMag();
    if (distsq > cd.interactradius * cd.interactradius)
        return 1;
    canprogress = distsq < cd.progressionradius * cd.progressionradius;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14HoloArcInteractCS::CalcArcPoint(const C3Vector &trackpos, const CQuaternion &trackorientation, float radius, float value) const
{
    C3Vector fwd = trackorientation.LeftMultUnitZ();
    C3Vector right = -trackorientation.LeftMultUnitX();
    float trackz = trackpos.Dot(fwd);
    C3Vector xytrackpos = trackpos - trackz * fwd;
    float angle = value * 3.14159274f;
    CQuaternion rot = CQuaternion::QFromAngleAxis(angle, -fwd);
    C3Vector arcpoint = xytrackpos + (right * rot) * radius + trackz * fwd;
    return arcpoint;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HoloArcInteractCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    CComponentSystem::OnComponentEnabled(hcomp);
    RAD_ASSERT(IsComponentValid(hcomp));
    SR14HoloArcInteractCI &ci = components.Get(hcomp);
    if (ci.flags.True(eSphereActive))
        SendHoloEvent(hcomp, kHoloRadSphereActivateEvent);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HoloArcInteractCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    CComponentSystem::OnComponentDisabled(hcomp);
    RAD_ASSERT(IsComponentValid(hcomp));
    SetHologramActive(hcomp, 0);
    SR14HoloArcInteractCI &ci = components.Get(hcomp);
    if (ci.flags.True(eSphereActive))
        SendHoloEvent(hcomp, kHoloRadSphereDeactivateEvent);
    ci.flags.Clear(eWasHeld);
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloArcInteractCS::InitHoloArcInteractCI(SR14HoloArcInteractCI &ci, const SR14HoloArcInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *data)
{
    SInitHoloArcInteractCI &init = *static_cast<SInitHoloArcInteractCI *>(data);
    ci.dataidx = dataidx;
    ci.flags = 0;
    ci.touchinteract = init.tics->Component(compid.actor, kEmptySymbol);
    if (!init.tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 201, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init.iocs->Component(compid.actor, kEmptySymbol);
    if (!init.iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 207, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init.iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.transform = init.tcs->Component(compid.actor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 215, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initialpos = init.tcs->LocalPosition(ci.transform);
    const SR14HoloArcInteractCD::SInitData &initdata = cd.initdatatable[dataidx];
    SActor trackactor((unsigned short)0xffff);
    if (!gamespace->LocalActor(initdata.trackactor.NodeID(), trackactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 227, RAD_SYM("RAD:DATA ERROR"), "Invalid track actor %s specified on holo arc actor %s", initdata.trackactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.tracktransform = init.tcs->Component(trackactor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.tracktransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 233, RAD_SYM("RAD:DATA ERROR"), "Invalid transform comp for track actor %s", initdata.trackactor.NodeID().String());
    ci.initialtracktrans = init.tcs->LocalTransform(ci.tracktransform);
    SActor animatedactor((unsigned short)0xffff);
    if (!gamespace->LocalActor(initdata.animatedactor.NodeID(), animatedactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 243, RAD_SYM("RAD:DATA ERROR"), "Invalid animated actor %s specified on holo arc actor %s", initdata.animatedactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    SCompactPoolHandle hanim = init.acs->Component(animatedactor, kEmptySymbol);
    if (!init.acs->IsComponentValid(hanim))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 249, RAD_SYM("RAD:DATA ERROR"), "Invalid anim comp for animated actor %s", initdata.animatedactor.NodeID().String());
    ci.blender = RAD_NEW_IN_(*mspace, SSimpleBlender)();
    init.acs->RegisterBlender(hanim, initdata.blendername, &ci.blender->blender);
    CModelCS *modelcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    SCompactPoolHandle hmodel = modelcs->Component(compid.actor, kEmptySymbol);
    modelcs->SetOffsetPosition(hmodel, C3Vector::zero);
    CLocalComponentHandle<CPhysicsCS> physics;
    physics = init.tics->Physics(ci.touchinteract);
    CPhysicsCS *physicscs = physics.ComponentSystem<CPhysicsCS>()->GetST();
    physicscs->EnableIntegration(physics.Component(), 0);
    init.tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    ci.graboffset.priority = SR14GrabOffset::eHoloInteract;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloArcInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloArcInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloArcInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 295, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitHoloArcInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 304, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoarcinteractcs.cpp", 306, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    erval = InitializeComponentsFromData(data, components, &CR14HoloArcInteractCS::InitHoloArcInteractCI, &init);
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SR14TouchInteractUtils::BindSinglePressFace3Input(inputhandle, (unsigned __int64)this);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloArcInteractCS::RemoveReferences()
{
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine {
namespace NRadGame {

int CR14HoloArcInteractCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        SR14HoloArcInteractCI &ci = components.entries[i];
        CAllocator *allocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(mspace);
        mspace->Free(CMemory::Destruct(ci.blender));
        CMemoryContext::SetCurrent(allocator);
        ci.blender = nullptr;
    }
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}

}
}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloArcInteractCS::SaveLoadCI(CGameSaveStream &stream, SCompactPoolHandle hcomp)
{
    SR14HoloArcInteractCI &ci = components.Get(hcomp);
    stream.Copy(ci.flags);
    stream.Copy(ci.blender->cur);
    if (stream.Loading()) {
        ci.flags.Set(eHologramActive);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HoloArcInteractCS::Reset(SCompactPoolHandle hcomp)
{
    CTransformCS::MT *transformcs = gamespace->FindComponentSystemMT<CTransformCS>();
    SR14HoloArcInteractCI &ci = components.Get(hcomp);
    transformcs->DeferredSetLocalPosition(ci.transform, ci.initialpos);
    ci.blender->cur = 0.0f;
    if (ci.flags.True(eSphereActive))
        SendHoloEvent(hcomp, kHoloRadSphereDeactivateEvent);
    ci.flags.Clear(eWasHeld | eSphereActive);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloArcInteractCS::UpdateAfterPlayer()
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
    float coneangle = kHoloArcInteractConeAngle * 0.0174532924f;

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14HoloArcInteractCI &ci = components.entries[i];
        const SR14HoloArcInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

        CTransfQ worldtoparent = tcs->ComputeWorldToParentTransfQ(ci.transform);
        righthandtrans = CTransfQ::Combine(wrighthandtrans, worldtoparent);
        lefthandtrans = CTransfQ::Combine(wlefthandtrans, worldtoparent);
        finaltrans = CTransfQ::Combine(wfinaltrans, worldtoparent);
        playertrans = CTransfQ::Combine(wplayertrans, worldtoparent);

        CTransfQ curtrans = tcs->LocalTransform(ci.transform);
        CTransfQS closesthandtrans;
        float closestdistsq = 3.402823466e+38f;
        for (unsigned __int64 j = 0; j < 2; j++)
        {
            CTransfQS handtrans(j == 0 ? lefthandtrans : righthandtrans);
            float distsq = (handtrans.T() - curtrans.T()).SquaredMag();
            if (distsq < closestdistsq)
            {
                closestdistsq = distsq;
                closesthandtrans = handtrans;
            }
        }
        unsigned int activatehologram = closestdistsq < cd.activateradius * cd.activateradius;
        unsigned int deactivatehologram = closestdistsq > cd.deactivateradius * cd.deactivateradius;
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        const unsigned short idx = components.GetEntryIndex(hcomp);
        SComponentID compid = components.owners[idx];
        if (activatehologram)
            SetHologramActive(hcomp, 1);
        else if (deactivatehologram)
            SetHologramActive(hcomp, 0);

        unsigned int held = tics->Held(ci.touchinteract);
        EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
        if (ci.flags.True(eHologramActive))
        {
            unsigned int activatepressed = SR14TouchInteractUtils::Input0Pressed(inputhandle, (unsigned __int64)this, finaltrans, ci.initialpos);
            if (activatepressed)
            {
                if (CMath::FuzzyCmpEQ(ci.blender->cur, 0.0f, 4.76837158e-07f))
                {
                    ci.blender->cur = 1.0f;
                    SendHoloEvent(hcomp, kHoloRadSphereActivateEvent);
                }
                else
                {
                    ci.blender->cur = 0.0f;
                    SendHoloEvent(hcomp, kHoloRadSphereDeactivateEvent);
                }
            }
            const C3Vector &trackpos = ci.initialtracktrans.T();
            const CQuaternion &trackrot = ci.initialtracktrans.R();
            CQuaternion trackorientation = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloArcInteractBillboardStyle, finaltrans, playertrans, trackpos,
                                                                                            trackrot, coneangle);
            C3Vector initarcpoint = CalcArcPoint(trackpos, trackrot, cd.arcradius, ci.blender->cur);
            CTransfQ billboardtrans(trackpos, trackorientation);
            CTransfQ maintrans(initarcpoint, trackrot);
            maintrans.Append(ci.initialtracktrans.Inverse());
            maintrans.Append(billboardtrans);
            if (!held)
            {
                if (ci.flags.True(eWasHeld))
                {
                    playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                    C3Vector lastarcpoint = CalcArcPoint(trackpos, trackorientation, cd.arcradius, ci.blender->cur);
                    maintrans.SetR(trackrot);
                    maintrans.SetT(lastarcpoint);
                    maintrans.Append(ci.initialtracktrans.Inverse());
                    maintrans.Append(billboardtrans);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    ci.flags.Clear(eWasHeld);
                }
                tcs->DeferredSetLocalPosition(ci.transform, maintrans.T());
                CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                unsigned int dummy = 0;
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), maintrans.R(), maintrans.T(), cd, dummy);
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
                    ci.graboffset.transform = CTransfQ::identity;
                    ci.graboffset.arm = grabbingarm;
                    playercs->AddGrabOffset(hplayernavpool, ci.graboffset);
                    ci.flags.Set(eWasHeld);
                }
                tics->MoveToGrabbingHand(ci.touchinteract);
                CTransfQ whandtrans = grabbingarm == eLeftArm ? wlefthandtrans : wrighthandtrans;
                C3Vector handpos = CTransfQ::Combine(whandtrans, tics->ComputeWorldToParentTransfQ(ci.touchinteract)).T();
                C3Vector fwd = trackorientation.LeftMultUnitZ().Normalized();
                float handz = handpos.Dot(fwd);
                C3Vector xyhandpos = handpos - handz * fwd;
                float trackz = trackpos.Dot(fwd);
                C3Vector xytrackpos = trackpos - trackz * fwd;
                C3Vector tohand = (xyhandpos - xytrackpos).Normalized();
                C3Vector right = -trackorientation.LeftMultUnitX().Normalized();
                float dottohand = CMath::Clamp(right.Dot(tohand), -1.0f, 1.0f);
                C3Vector arcpoint = xytrackpos + tohand * cd.arcradius + trackz * fwd;
                unsigned int clamparcangle = 0;
                float clampedvalue = 0.0f;
                C3Vector up = trackorientation.LeftMultUnitY();
                if (up.Dot(xyhandpos) < up.Dot(xytrackpos))
                {
                    clamparcangle = 1;
                    float trackx = right.Dot(trackpos);
                    float arcx = right.Dot(arcpoint);
                    if (arcx > trackx)
                    {
                        arcpoint = ci.initialpos;
                    }
                    else
                    {
                        arcpoint = trackpos - right * cd.arcradius;
                        clampedvalue = 3.14159274f;
                    }
                }
                unsigned int canprogress = 0;
                unsigned int outofrange = CalcOutOfRange(handpos, trackorientation, arcpoint, cd, canprogress);
                if (outofrange)
                {
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
                else if (canprogress)
                {
                    float arcangle = clamparcangle ? clampedvalue : CMath::Abs(CMath::ArcCos(dottohand));
                    ci.blender->cur = CMath::Clamp(arcangle / 3.14159274f, 0.0f, 1.0f);
                    iocs->SetOutput(ci.interactoutput, ci.blender->cur);
                }
            }
            if (ci.flags.True(eSphereActive))
            {
                if (ci.blender->cur < cd.sphereinactiveblenderval)
                {
                    SendHoloEvent(hcomp, kHoloRadSphereDeactivateEvent);
                    ci.flags.Clear(eSphereActive);
                }
            }
            else if (ci.blender->cur >= cd.sphereactiveblenderval)
            {
                SendHoloEvent(hcomp, kHoloRadSphereActivateEvent);
                ci.flags.Set(eSphereActive);
            }
            tcs->DeferredSetLocalRotation(ci.tracktransform, trackorientation);
            tcs->DeferredSetLocalRotation(ci.transform, maintrans.R());
        }
        else
        {
            if (held)
                playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
            if (tics->Enabled(ci.touchinteract, eEnableComponent))
                tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
        }
    }
}
}}
