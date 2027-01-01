#include "game/r14/r14components/cr14holoholdinteractcs.h"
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
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHoloHoldInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CAnimationCS * acs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHoloHoldInteractCI) == 32, "sizeof NRadEngine::NRadGame::SInitHoloHoldInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloHoldInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitHoloHoldInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloHoldInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitHoloHoldInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloHoldInteractCI, acs) == 16, "offsetof NRadEngine::NRadGame::SInitHoloHoldInteractCI::acs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHoloHoldInteractCI, tcs) == 24, "offsetof NRadEngine::NRadGame::SInitHoloHoldInteractCI::tcs");
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/cmodelcs.h"

namespace NRadEngine {
extern const float kHoloHoldInteractConeAngle;
extern const unsigned __int64 kHoloHoldInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHoloCompleteEvent = RAD_SYM("HoloComplete");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}

namespace NRadEngine {
namespace NRadGame {
int SR14HoloHoldInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    if (s.Loading())
        graboffset.Invalidate();
    return static_cast<CR14HoloHoldInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}
namespace NRadEngine { namespace NRadGame {

void CR14HoloHoldInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14HoloHoldInteractCI &ci = components.Get(h);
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
unsigned int CR14HoloHoldInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos,
                                                    const SR14HoloHoldInteractCD::SRuntimeData &cd, float &outdist) const
{
    C3Vector fwd = curori.LeftMultUnitZ();
    float handlezdist = handpos.Dot(fwd);
    float initzdist = initpos.Dot(fwd);
    outdist = handlezdist - initzdist;
    if (outdist <= -cd.maxpushdistance || outdist > cd.maxpulldistance)
        return 1;
    C3Vector left = curori.LeftMultUnitX();
    C3Vector up = curori.LeftMultUnitY();
    C2Vector handxy(handpos.Dot(left), handpos.Dot(up));
    C2Vector initxy(initpos.Dot(left), initpos.Dot(up));
    if ((handxy - initxy).SquaredMag() > cd.interactradius * cd.interactradius)
        return 1;
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HoloHoldInteractCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    CComponentSystem::OnComponentDisabled(hcomp);
    RAD_ASSERT(IsComponentValid(hcomp));
    SetHologramActive(hcomp, 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloHoldInteractCS::InitHoloHoldInteractCI(SR14HoloHoldInteractCI &ci, const SR14HoloHoldInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *context)
{
    SInitHoloHoldInteractCI *init = (SInitHoloHoldInteractCI *)context;
    ci.dataidx = dataidx;
    ci.roll = 0.0f;
    const SR14HoloHoldInteractCD::SInitData &id = cd.initdatatable[dataidx];
    ci.blenderscale = 30.0f / id.numanimframes;
    ci.touchinteract = init->tics->Component(compid.actor, kEmptySymbol);
    if (!init->tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 149, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init->iocs->Component(compid.actor, kEmptySymbol);
    if (!init->iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 155, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init->iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.transform = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 163, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initialtrans = init->tcs->LocalTransform(ci.transform);
    SActor sphereactor;
    if (!gamespace->LocalActor(id.sphereactor.NodeID(), sphereactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 173, RAD_SYM("RAD:DATA ERROR"), "Invalid sphere actor %s specified on actor %s", id.sphereactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.spheretransform = init->tcs->Component(sphereactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.spheretransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 178, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(sphereactor));
    ci.initialspheretrans = init->tcs->LocalTransform(ci.spheretransform);
    SActor gripactor;
    if (!gamespace->LocalActor(id.gripactor.NodeID(), gripactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 188, RAD_SYM("RAD:DATA ERROR"), "Invalid grip actor %s specified on actor %s", id.gripactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.griptransform = init->tcs->Component(gripactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.griptransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 193, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(gripactor));
    SActor trackactor;
    if (!gamespace->LocalActor(id.trackactor.NodeID(), trackactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 200, RAD_SYM("RAD:DATA ERROR"), "Invalid track actor %s specified on actor %s", id.trackactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.tracktransform = init->tcs->Component(trackactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.tracktransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 205, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(trackactor));
    SActor targetactor;
    if (!gamespace->LocalActor(id.targetactor.NodeID(), targetactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 212, RAD_SYM("RAD:DATA ERROR"), "Invalid target actor %s specified on actor %s", id.targetactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.targettransform = init->tcs->Component(targetactor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.targettransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 217, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(targetactor));
    const CTransfQ spheretransinv = ci.initialspheretrans.Inverse();
    ci.localtrans = ci.initialtrans;
    ci.localtrans.Append(spheretransinv);
    ci.targetlocaltrans = init->tcs->LocalTransform(ci.targettransform);
    ci.targetlocaltrans.Append(spheretransinv);
    ci.tracklocaltrans = init->tcs->LocalTransform(ci.tracktransform);
    ci.tracklocaltrans.Append(spheretransinv);
    ci.blender = RAD_NEW_IN_(*mspace, SSimpleBlender);
    for (unsigned __int64 i = 0; i < id.animatedactors.Used(); ++i) {
        SActor animatedactor;
        if (!gamespace->LocalActor(id.animatedactors[i].NodeID(), animatedactor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 240, RAD_SYM("RAD:DATA ERROR"), "Invalid animated actor %s specified on holo hold actor %s", id.animatedactors[i].NodeID().String(), gamespace->ActorDisplayName(compid.actor));
        const SCompactPoolHandle ah = init->acs->Component(animatedactor, kEmptySymbol);
        if (!init->acs->IsComponentValid(ah))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 246, RAD_SYM("RAD:DATA ERROR"), "Invalid anim comp for animated actor %s", id.animatedactors[i].NodeID().String());
        init->acs->RegisterBlender(ah, id.blendername, &ci.blender->blender);
    }
    CLocalComponentHandle<CPhysicsCS> phys;
    phys = init->tics->Physics(ci.touchinteract);
    phys.ComponentSystem<CPhysicsCS>()->GetST()->EnableIntegration(phys.Component(), 0);
    init->tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    ci.graboffset.priority = SR14GrabOffset::eHoloInteract;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloHoldInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HoloHoldInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HoloHoldInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 288, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitHoloHoldInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 297, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14holoholdinteractcs.cpp", 299, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    erval = InitializeComponentsFromData(data, components, &CR14HoloHoldInteractCS::InitHoloHoldInteractCI, &init);
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SR14TouchInteractUtils::BindSinglePressFace3Input(inputhandle, (unsigned __int64)this);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HoloHoldInteractCS::RemoveReferences()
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

int CR14HoloHoldInteractCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        SR14HoloHoldInteractCI &ci = components.entries[i];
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
int CR14HoloHoldInteractCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SR14HoloHoldInteractCI &ci = components.Get(hcomp);
    s.Copy(ci.flags);
    s.Copy(ci.blender->cur);
    s.Copy(ci.roll);
    if (s.Loading()) {
        ci.flags.Set(eHologramActive);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HoloHoldInteractCS::UpdateAfterPlayer()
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
    float coneangle = kHoloHoldInteractConeAngle * 0.0174532924f;
    float dt = GameSpaceClock()->TimeDelta();

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14HoloHoldInteractCI &ci = components.entries[i];
        const SR14HoloHoldInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

        CTransfQ worldtoparent = tcs->ComputeWorldToParentTransfQ(ci.transform);
        righthandtrans = CTransfQ::Combine(wrighthandtrans, worldtoparent);
        lefthandtrans = CTransfQ::Combine(wlefthandtrans, worldtoparent);
        finaltrans = CTransfQ::Combine(wfinaltrans, worldtoparent);
        playertrans = CTransfQ::Combine(wplayertrans, worldtoparent);

        float newoutput = 0.0f;
        CTransfQS closesthandtrans;
        float closestdistsq = 3.402823466e+38f;
        C3Vector curpos = tcs->LocalPosition(ci.transform);
        C3Vector interactpos = ci.initialtrans.T();
        for (unsigned __int64 j = 0; j < 2; j++)
        {
            CTransfQS handtrans(j == 0 ? lefthandtrans : righthandtrans);
            float distsq = (handtrans.T() - curpos).SquaredMag();
            if (distsq < closestdistsq)
            {
                closestdistsq = distsq;
                closesthandtrans = handtrans;
            }
        }
        unsigned int activatehologram = closestdistsq < cd.activateradius * cd.activateradius;
        unsigned int deactivatehologram = closestdistsq > cd.deactivateradius * cd.deactivateradius;
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        if (activatehologram)
            SetHologramActive(hcomp, 1);
        else if (deactivatehologram)
            SetHologramActive(hcomp, 0);

        unsigned int held = tics->Held(ci.touchinteract);
        EArm grabbingarm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
        const unsigned short idx = components.GetEntryIndex(hcomp);
        SComponentID compid = components.owners[idx];
        if (ci.flags.True(eHologramActive))
        {
            unsigned int activatepressed = SR14TouchInteractUtils::Input0Pressed(inputhandle, (unsigned __int64)this, CTransfQS(finaltrans), interactpos);
            if (activatepressed)
            {
                ci.blender->cur = 1.0f;
                gamespace->SendComponentEvent(kHoloCompleteEvent, compid.actor, compid.componentname);
            }
            const C3Vector &spherepos = ci.initialspheretrans.T();
            CQuaternion orientation = SR14TouchInteractUtils::CalcBillboardOrientation(kHoloHoldInteractBillboardStyle, finaltrans, playertrans, spherepos,
                                                                                       ci.initialspheretrans.R(), coneangle);
            CTransfQ maintrans(spherepos, orientation);
            CTransfQ griptrans = ci.localtrans;
            if (ci.flags.True(eComplete))
            {
                griptrans = ci.targetlocaltrans;
                CTransfQ trans = griptrans;
                trans.Append(maintrans);
                tcs->DeferredSetLocalTransform(ci.transform, trans);
                CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                ci.roll = CMath::Wrap(ci.roll + dt * cd.rotationspeed, 0.0f, 6.28318548f);
            }
            else if (!held)
            {
                playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                CTransfQ trans = ci.localtrans;
                trans.Append(maintrans);
                tcs->DeferredSetLocalTransform(ci.transform, trans);
                CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(ci.touchinteract);
                phys.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(phys.Component(), 1);
                if (ci.flags.True(eWasHeld))
                {
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                    ci.flags.Clear(eWasHeld);
                }
                if (CMath::FuzzyCmpEQ(ci.blender->cur, 1.0f, 4.76837158e-07f))
                    griptrans = ci.targetlocaltrans;
                float temp;
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), orientation, tcs->LocalPosition(ci.targettransform), cd, temp);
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
                ci.roll = CMath::Wrap(ci.roll + dt * cd.rotationspeed, 0.0f, 6.28318548f);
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
                float zdiff = 0.0f;
                unsigned int outofrange = CalcOutOfRange(handpos, orientation, tcs->LocalPosition(ci.targettransform), cd, zdiff);
                if (outofrange)
                {
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                    if (CMath::FuzzyCmpGE(ci.blender->cur, 1.0f, 4.76837158e-07f))
                        griptrans = ci.targetlocaltrans;
                }
                else if (ci.flags.False(eCanProgress))
                {
                }
                else if (CMath::FuzzyCmpLT(ci.blender->cur, 1.0f, 4.76837158e-07f))
                {
                    ci.blender->cur = CMath::Min(ci.blender->cur + dt * ci.blenderscale, 1.0f);
                }
                else
                {
                    if (!tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredEnableComponent(ci.touchinteract, eEnableComponent);
                    griptrans = ci.targetlocaltrans;
                    newoutput = CMath::FuzzyCmpLE(zdiff, 0.0f, 4.76837158e-07f) ? 1.0f : 1.0f - CMath::Min(zdiff / cd.tracklength, 1.0f);
                    if (CMath::FuzzyCmpGE(newoutput, 1.0f, 4.76837158e-07f))
                    {
                        if (held)
                            playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                        if (tics->Enabled(ci.touchinteract, eEnableComponent))
                            tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                        ci.flags.Set(eComplete);
                        tcs->DeferredSetLocalPosition(ci.transform, tcs->LocalPosition(ci.targettransform));
                        gamespace->SendComponentEvent(kHoloCompleteEvent, compid.actor, compid.componentname);
                    }
                }
            }
            CQuaternion rollrot = CQuaternion::QFromAngleAxis(ci.roll, C3Vector::unitz);
            CTransfQ trans = ci.tracklocaltrans;
            trans.Append(maintrans);
            tcs->DeferredSetLocalTransform(ci.tracktransform, trans);
            trans = ci.targetlocaltrans;
            trans.Append(maintrans);
            trans.R() *= rollrot;
            tcs->DeferredSetLocalTransform(ci.targettransform, trans);
            griptrans.Append(maintrans);
            griptrans.R() *= rollrot;
            tcs->DeferredSetLocalTransform(ci.griptransform, griptrans);
        }
        else
        {
            if (held)
            {
                playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                ci.flags.Clear(eWasHeld);
            }
            if (tics->Enabled(ci.touchinteract, eEnableComponent))
                tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
        }
        iocs->SetOutput(ci.interactoutput, newoutput);
    }
}
}}
