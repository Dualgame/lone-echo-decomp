#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "game/cncagamespace.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "engine/libs/animation/blenderutils.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHoloRingsInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHoloRingsInteractCI) == 32, "sizeof NRadEngine::NRadGame::SInitHoloRingsInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloRingsInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitHoloRingsInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloRingsInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitHoloRingsInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloRingsInteractCI, mcs) == 16, "offsetof NRadEngine::NRadGame::SInitHoloRingsInteractCI::mcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloRingsInteractCI, tcs) == 24, "offsetof NRadEngine::NRadGame::SInitHoloRingsInteractCI::tcs");

namespace NRadEngine {
extern const float kHoloRingsInteractConeAngle;
extern const unsigned __int64 kHoloRingsInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHoloCompleteEvent = RAD_SYM("HoloComplete");
static const CSymbol64 kHoloResetEvent = RAD_SYM("HoloReset");
static const CSymbol64 kRingNeutralEvent = RAD_SYM("RingNeutral");
static const CSymbol64 kRingFailedEvent = RAD_SYM("RingFailed");
static const CSymbol64 kRingSuccessEvent = RAD_SYM("RingSuccess");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}

#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
namespace NRadEngine {
namespace NRadGame {
int SR14HoloRingsInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    if (s.Loading())
        graboffset.Invalidate();
    return static_cast<CR14HoloRingsInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloRingsInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14HoloRingsInteractCI &ci = components.Get(h);
    if (active == ci.flags.True(eHologramActive))
        return;
    CSymbol64 eventname = kEmptySymbol;
    if (active)
    {
        CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
        tics->ForceWarpPhysics(ci.touchinteract);
        eventname = kHoloActivateEvent;
        EmitActivated(h);
    }
    else
    {
        eventname = kHoloDeactivateEvent;
        EmitDeactivated(h);
    }
    const unsigned short entryidx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[entryidx];
    gamespace->SendComponentEvent(eventname, compid.actor, compid.componentname);
    ci.flags.SetTo(eHologramActive, active);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HoloRingsInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos, const SR14HoloRingsInteractCD::SRuntimeData &cd) const
{
    C3Vector fwd = curori.LeftMultUnitZ();
    float handlezdist = handpos.Dot(fwd);
    float initzdist = initpos.Dot(fwd);
    float zdiff = handlezdist - initzdist;
    if (zdiff <= -cd.maxpushdistance || zdiff > cd.maxpulldistance)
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
}}

namespace NRadEngine { namespace NRadGame {

void CR14HoloRingsInteractCS::SetRingState(SCompactPoolHandle hcomp, ERingState targetstate)
{
    CSymbol64 eventname = kEmptySymbol;
    unsigned int sendevent = 0;
    unsigned int sendcompleteevent = 0;
    SR14HoloRingsInteractCI &ci = components.Get(hcomp);
    switch (targetstate)
    {
    case eRingNeutral:
        if (ci.flags.True(eRingInvalid))
        {
            sendevent = 1;
            eventname = kRingNeutralEvent;
            EmitRingNeutral(hcomp);
            ci.flags.Clear(eRingInvalid);
        }
        break;
    case eRingFailed:
        if (ci.flags.False(eRingInvalid))
        {
            sendevent = 1;
            eventname = kRingFailedEvent;
            EmitRingFailed(hcomp);
            ci.flags.Set(eRingInvalid);
        }
        break;
    case eRingSuccess:
        ++ci.curring;
        sendevent = 1;
        eventname = kRingSuccessEvent;
        EmitRingSuccess(hcomp);
        ci.flags.Clear(eRingInvalid);
        sendcompleteevent = InteractComplete(ci);
        break;
    default:
        RAD_ASSERT(0);
        break;
    }
    if (sendevent)
    {
        const unsigned short entryidx = components.GetEntryIndex(hcomp);
        SComponentID compid = components.owners[entryidx];
        gamespace->SendComponentEvent(eventname, compid.actor, compid.componentname);
        if (sendcompleteevent)
        {
            EmitCompleted(hcomp);
            gamespace->SendComponentEvent(kHoloCompleteEvent, compid.actor, compid.componentname);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloRingsInteractCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    RAD_ASSERT(IsComponentValid(hcomponent));
    SetHologramActive(hcomponent, 0);
}
}}

#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::InitHoloRingsInteractCI(SR14HoloRingsInteractCI &ci, const SR14HoloRingsInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitHoloRingsInteractCI *init = (SInitHoloRingsInteractCI *)context;
    ci.dataidx = dataidx;
    ci.curring = 0;
    ci.flags = 0;
    ci.prevoutputori.Identity();
    ci.touchinteract = init->tics->Component(compid.actor, kEmptySymbol);
    if (!init->tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 205, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init->iocs->Component(compid.actor, kEmptySymbol);
    if (!init->iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 211, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init->iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.transform = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 219, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initialtrans = init->tcs->LocalTransform(ci.transform);
    ci.initialtransinverse = ci.initialtrans.Inverse();
    const CTableXT<SR14HoloRingsInteractCD::SHoloRingData> &rings = cd.initdatatable[dataidx].rings;
    const unsigned __int64 n = rings.Used();
    ci.rings.SetUsed(n);
    float randang = 0.0f;
    for (unsigned __int64 i = 0; i < n; i++)
    {
        SActor ringactor;
        if (!gamespace->LocalActor(rings[i].ringactor.NodeID(), ringactor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 236, RAD_SYM("RAD:DATA ERROR"), "Invalid ring actor %s specified on holo ring actor %s", rings[i].ringactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
        SR14HoloRing &ring = ci.rings[i];
        ring.transform = init->tcs->Component(ringactor, kEmptySymbol);
        if (!init->tcs->IsComponentValid(ring.transform))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 243, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(ringactor));
        randang += cd.initdatatable[dataidx].randomangleoffset.Value();
        ring.initialtrans = init->tcs->LocalTransform(ring.transform);
        CQuaternion &ringrot = ring.initialtrans.R();
        ringrot *= CQuaternion::QFromAngleAxis(randang, C3Vector::unitz);
        init->tcs->SetLocalRotation(ring.transform, ringrot);
        ring.roll = 0.0f;
        ring.curzoffset = 0.0f;
        ring.model = init->mcs->Component(ringactor, kEmptySymbol);
        if (!init->mcs->IsComponentValid(ring.model))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 260, RAD_SYM("RAD:DATA ERROR"), "Invalid model component on actor %s", gamespace->ActorDisplayName(ringactor));
        const SR14HoloRingsInteractCD::SHoloRingData &ringdata = rings[i];
        const unsigned __int64 numrefs = ringdata.refpoints.Used();
        ring.refpoints.SetUsed(numrefs);
        for (unsigned __int64 j = 0; j < numrefs; j++)
        {
            ring.refpoints[j] = init->mcs->RefPointIndex(ring.model, ringdata.refpoints[j]);
            if (ring.refpoints[j] == (unsigned __int64)-1)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 271, RAD_SYM("RAD:DATA ERROR"), "Invalid refpoint %s for actor %s", ringdata.refpoints[j].String(), gamespace->ActorDisplayName(ringactor));
        }
    }
    CLocalComponentHandle<CPhysicsCS> phys;
    phys = init->tics->Physics(ci.touchinteract);
    phys.ComponentSystem<CPhysicsCS>()->GetST()->EnableIntegration(phys.Component(), 0);
    init->tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    ci.graboffset.priority = SR14GrabOffset::eHoloInteract;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "components/canimationcs.h"
namespace NRadEngine {
namespace NRadGame {
int CR14HoloRingsInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 311, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitHoloRingsInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 320, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoringsinteractcs.cpp", 322, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    erval = InitializeComponentsFromData(data, components, &CR14HoloRingsInteractCS::InitHoloRingsInteractCI, &init);
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SR14TouchInteractUtils::BindSinglePressFace3Input(inputhandle, (unsigned __int64)this);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::RemoveReferences()
{
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}
namespace NRadEngine { namespace NRadGame {
int CR14HoloRingsInteractCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SR14HoloRingsInteractCI &ci = components.Get(hcomp);
    s.Copy(ci.flags);
    s.Copy(ci.curring);
    for (unsigned __int64 i = 0; i < ci.rings.Used(); i++)
    {
        s.Copy(ci.rings[i].roll);
        s.Copy(ci.rings[i].curzoffset);
    }
    if (s.Loading())
    {
        ci.flags.Set(eHologramActive);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloRingsInteractCS::Reset(SCompactPoolHandle h)
{
    SR14HoloRingsInteractCI &ci = components.Get(h);
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    for (unsigned __int64 i = 0; i < ci.rings.Used(); i++)
    {
        SR14HoloRing &ring = ci.rings[i];
        ring.curzoffset = 0.0f;
        ring.roll = 0.0f;
    }
    tcs->DeferredSetLocalTransform(ci.transform, ci.initialtrans);
    ci.curring = 0;
    ci.prevoutputori.Identity();
    ci.flags.Clear(eRingInvalid | eComplete | eWasHeld);
    SComponentID compid = components.owners[components.GetEntryIndex(h)];
    gamespace->SendComponentEvent(kHoloResetEvent, compid.actor, compid.componentname);
    EmitReset(h);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloRingsInteractCS::UpdateAfterPlayer()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CModelCS::MT *mcs = gamespace->FindComponentSystemMT<CModelCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14InteractOutputCS::MT *iocs = gamespace->FindComponentSystemMT<CR14InteractOutputCS>();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playernav.Component();
    CTransfQ wrighthandtrans(playercs->FinalRightHandTransform(hplayernavpool, 1));
    CTransfQ wlefthandtrans(playercs->FinalLeftHandTransform(hplayernavpool, 1));
    CTransfQ wfinaltrans(playercs->FinalTransform(hplayernavpool));
    CTransfQ wplayertrans(playercs->Transform(hplayernavpool));
    CTransfQ righthandtrans, lefthandtrans, finaltrans, playertrans;
    float coneangle = kHoloRingsInteractConeAngle * 0.0174532924f;

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14HoloRingsInteractCI &ci = components.entries[i];
        const SR14HoloRingsInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

        CTransfQ worldtoparent = tcs->ComputeWorldToParentTransfQ(ci.transform);
        righthandtrans = CTransfQ::Combine(wrighthandtrans, worldtoparent);
        lefthandtrans = CTransfQ::Combine(wlefthandtrans, worldtoparent);
        finaltrans = CTransfQ::Combine(wfinaltrans, worldtoparent);
        playertrans = CTransfQ::Combine(wplayertrans, worldtoparent);

        float newoutput = 0.0f;
        CTransfQS closesthandtrans;
        float closestdistsq = 3.402823466e+38f;
        C3Vector interactpos = ci.initialtrans.T();
        CTransfQ curtrans = tcs->LocalTransform(ci.transform);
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
        SCompactPoolHandle ih = components.HandleFromCompactIndex(i);
        const unsigned short idx = components.GetEntryIndex(ih);
        SComponentID compid = components.owners[idx];
        if (activatehologram)
            SetHologramActive(ih, 1);
        else if (deactivatehologram)
            SetHologramActive(ih, 0);

        unsigned int held = tics->Held(ci.touchinteract);
        EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
        float delta = 0.0f;
        if (ci.flags.True(eHologramActive))
        {
            unsigned __int64 numrings = ci.rings.Used();
            unsigned int activatepressed = SR14TouchInteractUtils::Input0Pressed(inputhandle, (unsigned __int64)this, finaltrans, interactpos);
            if (activatepressed)
            {
                if (numrings <= 2)
                {
                    EmitCompleted(ih);
                    gamespace->SendComponentEvent(kHoloCompleteEvent, compid.actor, compid.componentname);
                }
                else
                {
                    SetRingState(ih, eRingSuccess);
                }
            }
            CTable<CTransfQ> ringtransforms(CMemParmsT<unsigned __int64>(numrings, 0, CThreadData<CStackAllocator, 0>::Instance()));
            ringtransforms.SetUsed(numrings, 0);
            CQuaternion originalori = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloRingsInteractBillboardStyle, finaltrans, playertrans, ci.initialtrans.T(), ci.initialtrans.R(), coneangle);
            CTransfQ billboardtrans(ci.initialtrans.T(), originalori);
            for (unsigned __int64 j = 0; j < numrings; j++)
            {
                SR14HoloRing &ring = ci.rings[j];
                CTransfQ ringtrans(ring.initialtrans.T(), ring.initialtrans.R());
                ringtrans.R() *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                ringtrans.Append(ci.initialtransinverse);
                ringtrans.Append(billboardtrans);
                ringtransforms[j] = ringtrans;
            }
            CQuaternion mainori = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloRingsInteractBillboardStyle, finaltrans, playertrans, curtrans.T(), curtrans.R(), coneangle);
            if (InteractComplete(ci))
            {
                if (ci.flags.True(eWasHeld))
                {
                    CTransfQ finalringtrans = ringtransforms[numrings - 1];
                    C3Vector finalringfwd = finalringtrans.R().LeftMultUnitZ();
                    float finalringzdist = finalringfwd.Dot(finalringtrans.T());
                    for (unsigned __int64 j = 0; j < numrings - 1; j++)
                    {
                        float ringzdist = finalringfwd.Dot(ringtransforms[j].T());
                        ci.rings[j].curzoffset = finalringzdist - ringzdist;
                    }
                    tcs->DeferredSetLocalPosition(ci.transform, ringtransforms[numrings - 1].T());
                    ci.flags.Clear(eWasHeld);
                }
                if (tics->Enabled(ci.touchinteract, eEnableComponent))
                    tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
            }
            else if (!held)
            {
                if (ci.flags.True(eWasHeld))
                {
                    EmitReleased(ih);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    C3Vector initringpos = ringtransforms[0].T();
                    tcs->DeferredSetLocalPosition(ci.transform, initringpos);
                    CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                    phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                    ci.rings[0].curzoffset = 0.0f;
                    for (unsigned __int64 j = 1; j <= ci.curring; j++)
                    {
                        C3Vector ringfwd = ringtransforms[j].R().LeftMultUnitZ();
                        ci.rings[j].curzoffset = initringpos.Dot(ringfwd) - ringtransforms[j].T().Dot(ringfwd);
                    }
                    ci.flags.Clear(eWasHeld);
                }
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), mainori, interactpos, cd);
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
                tics->MoveToGrabbingHand(ci.touchinteract);
                CTransfQ whandtrans = grabbingarm == eLeftArm ? wlefthandtrans : wrighthandtrans;
                CTransfQ handtrans = CTransfQ::Combine(whandtrans, tics->ComputeWorldToParentTransfQ(ci.touchinteract));
                C3Vector handpos = handtrans.T();
                for (unsigned __int64 j = 0; j <= ci.curring; j++)
                {
                    C3Vector ringfwd = ringtransforms[j].R().LeftMultUnitZ();
                    ci.rings[j].curzoffset = handpos.Dot(ringfwd) - ringtransforms[j].T().Dot(ringfwd);
                }
                CQuaternion curoutputori = originalori.Conjugate() * handtrans.R();
                if (ci.flags.False(eWasHeld))
                {
                    ci.prevoutputori = curoutputori;
                    EmitGrabbed(ih);
                    gamespace->SendComponentEvent(kHoloGrabbedEvent, compid.actor, compid.componentname);
                    ci.graboffset.arm = grabbingarm;
                    ci.graboffset.transform = CTransfQ::identity;
                    playercs->AddGrabOffset(hplayernavpool, ci.graboffset);
                    ci.flags.Set(eWasHeld);
                }
                C3Vector rotated = C3Vector::unitx * (curoutputori * ci.prevoutputori.Conjugate());
                delta = CMath::ArcTan2(rotated.y, rotated.x);
                ci.prevoutputori = curoutputori;
                unsigned int outofrange = CalcOutOfRange(handpos, mainori, interactpos, cd);
                if (outofrange)
                {
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    if (ci.flags.True(eRingInvalid))
                        SetRingState(ih, eRingNeutral);
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
                else
                {
                    SR14HoloRing &curring = ci.rings[ci.curring];
                    SR14HoloRing &targetring = ci.rings[ci.curring + 1];
                    CTransfQ curringtrans = tcs->LocalTransform(curring.transform);
                    C3Vector targetringpos = tcs->LocalPosition(targetring.transform);
                    C3Vector curringfwd = curringtrans.R().LeftMultUnitZ();
                    float curringdist = curringfwd.Dot(curringtrans.T());
                    float targetringdist = curringfwd.Dot(targetringpos);
                    float diff = targetringdist - curringdist;
                    if (diff > cd.ringdistancethreshold)
                    {
                        SetRingState(ih, eRingFailed);
                    }
                    else if (diff < -cd.ringdistancethreshold)
                    {
                        SetRingState(ih, eRingNeutral);
                    }
                    else
                    {
                        const CTransformData *tdata = mcs->RefPoint(curring.model, curring.refpoints[0]);
                        CTransfQ refpointtrans = tdata->trans;
                        refpointtrans.Append(mcs->ComputeLocalToWorldTransfQ(curring.model));
                        const C3Vector &curup = refpointtrans.R().LeftMultUnitY();
                        CTransfQ targettoworld = mcs->ComputeLocalToWorldTransfQ(targetring.model);
                        unsigned int success = 0;
                        for (unsigned __int64 j = 0; j < targetring.refpoints.Used(); j++)
                        {
                            tdata = mcs->RefPoint(targetring.model, targetring.refpoints[j]);
                            CTransfQ targetrefpointtrans = tdata->trans;
                            targetrefpointtrans.Append(targettoworld);
                            const C3Vector &targetup = targetrefpointtrans.R().LeftMultUnitY();
                            float ang = C3Vector::AngleBetweenUnit(curup, targetup);
                            if (CMath::Abs(ang) <= cd.ringanglethreshold)
                            {
                                SetRingState(ih, eRingSuccess);
                                success = 1;
                                C3Vector cross = curup.Cross(targetup).Normalized();
                                if (cross.Dot(refpointtrans.R().LeftMultUnitZ()) > 1.1920929e-07f)
                                    ang *= -1.0f;
                                targetring.roll += ang;
                                break;
                            }
                        }
                        if (!success)
                            SetRingState(ih, eRingFailed);
                    }
                }
            }
            newoutput = (float)ci.curring;
            tcs->DeferredSetLocalRotation(ci.transform, mainori);
            for (unsigned __int64 j = 0; j <= ci.curring; j++)
            {
                SR14HoloRing &ring = ci.rings[j];
                CQuaternion handrot = CQuaternion::QFromAngleAxis(delta, C3Vector::unitz);
                ring.roll += delta;
                ringtransforms[j].R() *= handrot;
                ringtransforms[j].T() += ringtransforms[j].R().LeftMultUnitZ() * ring.curzoffset;
                tcs->DeferredSetLocalTransform(ci.rings[j].transform, ringtransforms[j]);
            }
            for (unsigned __int64 j = ci.curring + 1; j < numrings; j++)
            {
                SR14HoloRing &ring = ci.rings[j];
                ringtransforms[j].T() += ringtransforms[j].R().LeftMultUnitZ() * ring.curzoffset;
                tcs->DeferredSetLocalTransform(ci.rings[j].transform, ringtransforms[j]);
            }
        }
        else
        {
            if (held)
                playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
            if (tics->Enabled(ci.touchinteract))
                tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
        }
        iocs->SetOutput(ci.interactoutput, newoutput);
    }
}
}}
