#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "game/cncagamespace.h"
#include "numerics/c2vector.h"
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
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHoloControlPanelInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHoloControlPanelInteractCI) == 32, "sizeof NRadEngine::NRadGame::SInitHoloControlPanelInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloControlPanelInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitHoloControlPanelInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloControlPanelInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitHoloControlPanelInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloControlPanelInteractCI, mcs) == 16, "offsetof NRadEngine::NRadGame::SInitHoloControlPanelInteractCI::mcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloControlPanelInteractCI, tcs) == 24, "offsetof NRadEngine::NRadGame::SInitHoloControlPanelInteractCI::tcs");

namespace NRadEngine {
extern const float kHoloControlPanelInteractConeAngle;
extern const unsigned __int64 kHoloControlPanelInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHoloResetEvent = RAD_SYM("HoloReset");
static const CSymbol64 kHoloPointCompleteEvent = RAD_SYM("HoloPointComplete");
static const CSymbol64 kHoloPuzzleCompleteEvent = RAD_SYM("HoloPuzzleComplete");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}

#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/cmodelcs.h"
#include "components/canimationcs.h"
namespace NRadEngine {
namespace NRadGame {
int SR14HoloControlPanelInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    if (s.Loading())
        graboffset.Invalidate();
    return static_cast<CR14HoloControlPanelInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloControlPanelInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14HoloControlPanelInteractCI &ci = components.Get(h);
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

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HoloControlPanelInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos, const SR14HoloControlPanelInteractCD::SRuntimeData &cd) const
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
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloControlPanelInteractCS::Advance(SCompactPoolHandle h)
{
    SR14HoloControlPanelInteractCI &ci = components.Get(h);
    SComponentID compid = components.owners[components.GetEntryIndex(h)];
    gamespace->SendComponentEvent(kHoloPointCompleteEvent, compid.actor, compid.componentname);
    if (InteractComplete(ci))
        gamespace->SendComponentEvent(kHoloPuzzleCompleteEvent, compid.actor, compid.componentname);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HoloControlPanelInteractCS::ResetPointIndices(SR14HoloControlPanelInteractCI &ci) const
{
    for (unsigned __int64 i = ci.pointindices.Used(); i < ci.pointindices.Allocated(); ++i) {
        if (ci.pointindices.Used() >= ci.pointindices.Allocated()) {
            unsigned __int64 toexpand = CMath::Max(ci.pointindices.Expansion(), ci.pointindices.Allocated());
            unsigned __int64 newsize = (ci.pointindices.Allocated() + toexpand) * sizeof(unsigned __int64);
            if (newsize != ci.pointindices.size) {
                void *actualmem = ci.pointindices.allocator->ReAlloc(ci.pointindices.size ? ci.pointindices.mem : 0, newsize);
                ci.pointindices.mem = actualmem;
                if (!newsize)
                    ci.pointindices.mem = (void *)-1;
                else if (newsize > ci.pointindices.size)
                    CMemory::Fill((char *)ci.pointindices.mem + ci.pointindices.size, 0, newsize - ci.pointindices.size);
                ci.pointindices.size = newsize;
            }
            ci.pointindices.iallocated += toexpand;
        }
        ++ci.pointindices.iused;
        ci.pointindices.SetEntry(ci.pointindices.iused - 1, &i);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloControlPanelInteractCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    RAD_ASSERT(IsComponentValid(hcomponent));
    SetHologramActive(hcomponent, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloControlPanelInteractCS::InitHoloControlPanelInteractCI(SR14HoloControlPanelInteractCI &ci, const SR14HoloControlPanelInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitHoloControlPanelInteractCI *init = (SInitHoloControlPanelInteractCI *)context;
    ci.dataidx = dataidx;
    ci.lasttouchedpoint = (unsigned __int64)-1;
    ci.targetstate = 0;
    ci.touchinteract = init->tics->Component(compid.actor, kEmptySymbol);
    if (!init->tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 171, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init->iocs->Component(compid.actor, kEmptySymbol);
    if (!init->iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 177, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init->iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.transform = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 185, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initialpos = init->tcs->LocalPosition(ci.transform);
    SActor sphereactor;
    const SR14HoloControlPanelInteractCD::SInitData &id = cd.initdatatable[dataidx];
    if (!gamespace->LocalActor(id.sphereactor.NodeID(), sphereactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 196, RAD_SYM("RAD:DATA ERROR"), "Invalid sphere actor %s specified on holo control panel actor %s", id.sphereactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    SCompactPoolHandle sth = init->tcs->Component(sphereactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(sth))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 202, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(sphereactor));
    ci.initialspheretrans = init->tcs->LocalTransform(sth);
    ci.initialspheretransinverse = ci.initialspheretrans.Inverse();
    const unsigned __int64 n = id.pointactors.Used();
    ci.pointtransforms.Setup(CMemParmsT<unsigned __int64>(n, 0, mspace), 0);
    ci.pointtransforms.SetUsed(n);
    ci.localpointtrans.Setup(CMemParmsT<unsigned __int64>(n, 0, mspace), 0);
    ci.localpointtrans.SetUsed(n);
    for (unsigned __int64 i = 0; i < n; i++)
    {
        SActor pointactor;
        if (!gamespace->LocalActor(id.pointactors[i].NodeID(), pointactor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 219, RAD_SYM("RAD:DATA ERROR"), "Invalid point actor %s specified on holo ctrl panel actor %s", id.pointactors[i].NodeID().String(), gamespace->ActorDisplayName(compid.actor));
        ci.pointtransforms[i] = init->tcs->Component(pointactor, kEmptySymbol);
        CTransfQ trans = init->tcs->LocalTransform(ci.pointtransforms[i]);
        trans.Append(ci.initialspheretransinverse);
        ci.localpointtrans[i] = trans;
    }
    ci.pointindices.Setup(CMemParmsT<unsigned __int64>(n, 0, mspace));
    ResetPointIndices(ci);
    const unsigned __int64 m = id.ringactors.Used();
    ci.rings.Setup(CMemParmsT<unsigned __int64>(m, 0, mspace), 0);
    ci.rings.SetUsed(m);
    for (unsigned __int64 i = 0; i < m; i++)
    {
        SActor ringactor;
        if (!gamespace->LocalActor(id.ringactors[i].NodeID(), ringactor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 243, RAD_SYM("RAD:DATA ERROR"), "Invalid animated actor %s specified on holo CP actor %s", id.ringactors[i].NodeID().String(), gamespace->ActorDisplayName(compid.actor));
        ci.rings[i].trans = init->tcs->Component(ringactor, kEmptySymbol);
        if (!init->tcs->IsComponentValid(ci.rings[i].trans))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 249, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(ringactor));
        ci.rings[i].roll = 0.0f;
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
int CR14HoloControlPanelInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloControlPanelInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloControlPanelInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 292, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitHoloControlPanelInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 301, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holocontrolpanelinteractcs.cpp", 303, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    erval = InitializeComponentsFromData(data, components, &CR14HoloControlPanelInteractCS::InitHoloControlPanelInteractCI, &init);
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SR14TouchInteractUtils::BindSinglePressFace3Input(inputhandle, (unsigned __int64)this);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloControlPanelInteractCS::RemoveReferences()
{
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloControlPanelInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloControlPanelInteractCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SR14HoloControlPanelInteractCI &ci = components.Get(hcomp);
    s.Copy(ci.flags);
    s.Copy(ci.lasttouchedpoint);
    s.Copy(ci.targetstate);
    s.CopyTable(ci.pointindices);
    for (unsigned __int64 i = 0; i < ci.rings.Used(); i++)
        s.Copy(ci.rings[i].roll);
    if (s.Loading())
    {
        ci.flags.Set(eHologramActive);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloControlPanelInteractCS::Reset(SCompactPoolHandle h, unsigned int fliptarget)
{
    SR14HoloControlPanelInteractCI &ci = components.Get(h);
    if (fliptarget)
        ci.targetstate = !ci.targetstate;
    ResetPointIndices(ci);
    ci.lasttouchedpoint = 0xffffffffffffffffull;
    SComponentID compid = components.owners[components.GetEntryIndex(h)];
    gamespace->SendComponentEvent(kHoloResetEvent, compid.actor, compid.componentname);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HoloControlPanelInteractCS::UpdateAfterPlayer()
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
    float coneangle = kHoloControlPanelInteractConeAngle * 0.0174532924f;
    float dt = GameSpaceClock()->TimeDelta();

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14HoloControlPanelInteractCI &ci = components.entries[i];
        const SR14HoloControlPanelInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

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
        EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
        if (ci.flags.True(eHologramActive))
        {
            unsigned int activatepressed = SR14TouchInteractUtils::Input0Pressed(inputhandle, (unsigned __int64)this, finaltrans, interactpos);
            if (activatepressed)
            {
                ci.pointindices.RemoveAll();
                gamespace->SendComponentEvent(kHoloPuzzleCompleteEvent, compid.actor, compid.componentname);
            }
            const C3Vector &initpos = ci.initialspheretrans.T();
            const CQuaternion &initrot = ci.initialspheretrans.R();
            CQuaternion orientation = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloControlPanelInteractBillboardStyle, finaltrans, playertrans, initpos, initrot, coneangle);
            CTransfQ billboardtrans(initpos, orientation);
            CTransfQ maintrans(interactpos, initrot);
            maintrans.Append(ci.initialspheretransinverse);
            maintrans.Append(billboardtrans);
            const CQuaternion &mainrot = maintrans.R();
            if (InteractComplete(ci))
            {
                if (ci.flags.True(eWasHeld))
                {
                    tcs->DeferredSetLocalPosition(ci.transform, ci.initialpos);
                    CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                    phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    ci.flags.Clear(eWasHeld);
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
            }
            else if (!held)
            {
                if (ci.flags.True(eWasHeld))
                {
                    C3Vector pos = ci.initialpos;
                    if (InteractStarted(ci))
                        pos = tcs->LocalPosition(ci.pointtransforms[ci.lasttouchedpoint]);
                    tcs->DeferredSetLocalPosition(ci.transform, pos);
                    CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                    phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    ci.flags.Clear(eWasHeld);
                }
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), mainrot, initpos, cd);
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
                    ci.graboffset.arm = grabbingarm;
                    ci.graboffset.transform = CTransfQ::identity;
                    playercs->AddGrabOffset(hplayernavpool, ci.graboffset);
                    ci.flags.Set(eWasHeld);
                }
                tics->MoveToGrabbingHand(ci.touchinteract);
                CTransfQ whandtrans = grabbingarm == eLeftArm ? wlefthandtrans : wrighthandtrans;
                C3Vector handpos = CTransfQ::Combine(whandtrans, tics->ComputeWorldToParentTransfQ(ci.touchinteract)).T();
                for (unsigned __int64 j = 0; j < ci.pointindices.Used();)
                {
                    C3Vector pointpos = tcs->LocalPosition(ci.pointtransforms[ci.pointindices[j]]);
                    float distsqr = (handpos - pointpos).SquaredMag();
                    if (distsqr < cd.distancethreshold * cd.distancethreshold)
                    {
                        ci.lasttouchedpoint = ci.pointindices[j];
                        ci.pointindices.SwapEntries(j, ci.pointindices.Last());
                        ci.pointindices.RemoveLast();
                        Advance(ih);
                        continue;
                    }
                    j++;
                }
                unsigned int outofrange = CalcOutOfRange(handpos, orientation, initpos, cd);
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
            newoutput = (float)ci.pointindices.Unused();
            tcs->DeferredSetLocalRotation(ci.transform, mainrot);
            for (unsigned __int64 j = 0; j < ci.pointtransforms.Used(); j++)
            {
                CTransfQ pointtrans = ci.localpointtrans[j];
                pointtrans.Append(billboardtrans);
                tcs->DeferredSetLocalTransform(ci.pointtransforms[j], pointtrans);
            }
            unsigned __int64 numtoroll = ci.targetstate == 0 ? ci.pointindices.Unused() : ci.pointindices.Used();
            for (unsigned __int64 j = 0; j < numtoroll; j++)
            {
                SR14HoloCPRing &ring = ci.rings[j];
                ring.roll = CMath::Wrap(ring.roll + dt * cd.ringrotationspeed, 0.0f, 6.28318548f);
            }
            for (unsigned __int64 j = 0; j < ci.rings.Used(); j++)
            {
                SR14HoloCPRing &ring = ci.rings[j];
                CQuaternion rot = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloControlPanelInteractBillboardStyle, finaltrans, playertrans, tcs->LocalPosition(ring.trans), initrot, coneangle);
                rot *= CQuaternion::QFromAngleAxis(ring.roll, C3Vector::unitz);
                tcs->DeferredSetLocalRotation(ring.trans, rot);
            }
            iocs->SetOutput(ci.interactoutput, newoutput);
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
