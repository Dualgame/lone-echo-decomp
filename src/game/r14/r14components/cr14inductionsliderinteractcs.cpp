#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/cncagamespace.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitInductionSliderInteractCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitInductionSliderInteractCI) == 24, "sizeof NRadEngine::NRadGame::SInitInductionSliderInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionSliderInteractCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitInductionSliderInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionSliderInteractCI, iocs) == 8, "offsetof NRadEngine::NRadGame::SInitInductionSliderInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionSliderInteractCI, tcs) == 16, "offsetof NRadEngine::NRadGame::SInitInductionSliderInteractCI::tcs");

namespace NRadEngine {
extern const float kSliderInteractConeAngle;
extern const unsigned __int64 kSliderInteractBillboardStyle;
}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHoloActivateEvent = RAD_SYM("HoloActivate");
static const CSymbol64 kHoloDeactivateEvent = RAD_SYM("HoloDeactivate");
static const CSymbol64 kHandEnterProxEvent = RAD_SYM("HandEnterProx");
static const CSymbol64 kHandExitProxEvent = RAD_SYM("HandExitProx");
static const CSymbol64 kHoloGrabbedEvent = RAD_SYM("HoloGrabbed");
static const CSymbol64 kHoloReleasedEvent = RAD_SYM("HoloReleased");
}}

#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine {
namespace NRadGame {
int SR14InductionSliderInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CR14InductionSliderInteractCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14InductionSliderInteractCS::SetHologramActive(SCompactPoolHandle h, unsigned int active)
{
    SR14InductionSliderInteractCI &ci = components.Get(h);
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
        CR14InteractOutputCS::MT *iocs = gamespace->FindComponentSystemMT<CR14InteractOutputCS>();
        iocs->SetOutput(ci.interactoutput, 0.0f);
    }
    const unsigned short idx = components.GetEntryIndex(h);
    SComponentID compid = components.owners[idx];
    gamespace->SendComponentEvent(eventname, compid.actor, compid.componentname);
    ci.flags.SetTo(eHologramActive, active);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14InductionSliderInteractCS::CalcOutOfRange(const C3Vector &handpos, const CQuaternion &curori, const C3Vector &initpos,
                                                           const SR14InductionSliderInteractCD::SRuntimeData &cd, float &outdist) const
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

namespace NRadEngine { namespace NRadGame {
void CR14InductionSliderInteractCS::OnComponentDisabled(SCompactPoolHandle hcomponent) { SetHologramActive(hcomponent, 0); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InductionSliderInteractCS::InitInductionSliderInteractCI(SR14InductionSliderInteractCI &ci, const SR14InductionSliderInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitInductionSliderInteractCI &init = *static_cast<SInitInductionSliderInteractCI *>(context);
    ci.dataidx = dataidx;
    ci.touchinteract = init.tics->Component(compid.actor, kEmptySymbol);
    if (!init.tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 144, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.interactoutput = init.iocs->Component(compid.actor, kEmptySymbol);
    if (!init.iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 150, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init.iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.transform = init.tcs->Component(compid.actor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 158, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initialtrans = init.tcs->LocalTransform(ci.transform);
    const SR14InductionSliderInteractCD::SInitData &id = data->initdatatable[dataidx];
    SActor trackactor((unsigned short)0xffff);
    if (!gamespace->LocalActor(id.trackactor.NodeID(), trackactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 169, RAD_SYM("RAD:DATA ERROR"), "Invalid track actor %s specified on induction slider actor %s", id.trackactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.tracktransform = init.tcs->Component(trackactor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.tracktransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 174, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(trackactor));
    SActor ringactor((unsigned short)0xffff);
    if (!gamespace->LocalActor(id.ringactor.NodeID(), ringactor))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 181, RAD_SYM("RAD:DATA ERROR"), "Invalid ring actor %s specified on induction slider actor %s", id.ringactor.NodeID().String(), gamespace->ActorDisplayName(compid.actor));
    ci.ringtransform = init.tcs->Component(ringactor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.ringtransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 186, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(ringactor));
    ci.locinitringtrans = init.tcs->LocalTransform(ci.ringtransform);
    ci.locinitringtrans.Append(ci.initialtrans.Inverse());
    CLocalComponentHandle<CPhysicsCS> phys;
    phys = init.tics->Physics(ci.touchinteract);
    CPhysicsCS *physicscs = phys.ComponentSystem<CPhysicsCS>()->GetST();
    physicscs->EnableIntegration(phys.Component(), 0);
    init.tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    ci.graboffset.priority = SR14GrabOffset::eHoloInteract;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InductionSliderInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14InductionSliderInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InductionSliderInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 228, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitInductionSliderInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!init.tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 236, RAD_SYM("RAD:DATA ERROR"), "No touch interact comp system available for init!");
    if (!init.iocs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductionsliderinteractcs.cpp", 238, RAD_SYM("RAD:DATA ERROR"), "No interact output comp system available for init!");
    return InitializeComponentsFromData(data, components, &CR14InductionSliderInteractCS::InitInductionSliderInteractCI, &init);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InductionSliderInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14InductionSliderInteractCS::SaveLoadCI(::NRadEngine::CGameSaveStream &s, ::NRadEngine::SCompactPoolHandle hcomp) {
    ::NRadEngine::NRadGame::SR14InductionSliderInteractCI &ci = components.Get(hcomp);

    s.Copy(ci.flags);

    if (s.Loading()) {
        ci.graboffset.id = 0xffffffff;
        ci.graboffset.arm = ::NRadEngine::NRadGame::eInvalidArm;
        ci.flags.Set(1, 0);
        SetHologramActive(hcomp, 0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14InductionSliderInteractCS::UpdateAfterPlayer()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14InteractOutputCS::MT *iocs = gamespace->FindComponentSystemMT<CR14InteractOutputCS>();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playernav.Component();
    CSoundCS::MT *soundcs = gamespace->FindComponentSystemMT<CSoundCS>();

    CTransfQ wrighthandtrans(playercs->FinalRightHandTransform(hplayernavpool, 1));
    CTransfQ wlefthandtrans(playercs->FinalLeftHandTransform(hplayernavpool, 1));
    CTransfQ wfinaltrans(playercs->FinalTransform(hplayernavpool));
    const CTransfQ &wplayertrans = CTransfQ(playercs->Transform(hplayernavpool));
    CTransfQ righthandtrans, lefthandtrans, finaltrans, playertrans;
    float coneangle = kSliderInteractConeAngle * 0.0174532924f;

    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        SR14InductionSliderInteractCI &ci = components.entries[i];
        const SR14InductionSliderInteractCD::SRuntimeData &cd = data->runtimedatatable[ci.dataidx];

        CTransfQ worldtoparent = tcs->ComputeWorldToParentTransfQ(ci.transform);
        righthandtrans = CTransfQ::Combine(wrighthandtrans, worldtoparent);
        lefthandtrans = CTransfQ::Combine(wlefthandtrans, worldtoparent);
        finaltrans = CTransfQ::Combine(wfinaltrans, worldtoparent);
        playertrans = CTransfQ::Combine(wplayertrans, worldtoparent);

        float newoutput = 0.0f;
        CTransfQ closesthandtrans;
        float closestdistsq = 3.402823466e+38f;
        C3Vector curpos = tcs->LocalPosition(ci.transform);
        C3Vector interactpos = ci.initialtrans.T();
        for (unsigned __int64 j = 0; j < 2; j++)
        {
            CTransfQ handtrans = j == 0 ? lefthandtrans : righthandtrans;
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
            if (ci.flags.False(eHandInProx))
            {
                if (closestdistsq <= 0.0625f)
                {
                    ci.flags.Set(eHandInProx);
                    gamespace->SendComponentEvent(kHandEnterProxEvent, compid.actor, compid.componentname);
                }
            }
            else if (closestdistsq > 0.0625f)
            {
                ci.flags.Clear(eHandInProx);
                gamespace->SendComponentEvent(kHandExitProxEvent, compid.actor, compid.componentname);
            }

            CQuaternion orientation = SR14TouchInteractUtils::CalcBillboardOrientation(kSliderInteractBillboardStyle, finaltrans, playertrans, curpos,
                                                                                       ci.initialtrans.R(), coneangle);
            float zdiff = 0.0f;
            if (!held)
            {
                tcs->DeferredSetLocalTransform(ci.transform, CTransfQ(interactpos, orientation));
                float temp;
                unsigned int outofrange = CalcOutOfRange(closesthandtrans.T(), orientation, interactpos, cd, temp);
                if (outofrange)
                {
                    if (tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                }
                else if (!tics->Enabled(ci.touchinteract, eEnableComponent))
                {
                    tics->DeferredEnableComponent(ci.touchinteract, eEnableComponent);
                }
                if (ci.flags.True(eWasHeld))
                {
                    ci.flags.Clear(eWasHeld);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                }
            }
            else
            {
                tics->MoveToGrabbingHand(ci.touchinteract);
                tcs->DeferredSetLocalRotation(ci.transform, orientation);
                CTransfQ whandtrans = grabbingarm == eLeftArm ? wlefthandtrans : wrighthandtrans;
                C3Vector handpos = CTransfQ::Combine(whandtrans, tics->ComputeWorldToParentTransfQ(ci.touchinteract)).T();
                if (ci.flags.False(eWasHeld))
                {
                    ci.flags.Set(eWasHeld);
                    ci.graboffset.transform = CTransfQ::identity;
                    ci.graboffset.arm = grabbingarm;
                    playercs->AddGrabOffset(hplayernavpool, ci.graboffset);
                    gamespace->SendComponentEvent(kHoloGrabbedEvent, compid.actor, compid.componentname);
                }
                unsigned int outofrange = CalcOutOfRange(handpos, orientation, interactpos, cd, zdiff);
                if (outofrange)
                {
                    playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                    playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
                    if (tics->Enabled(ci.touchinteract))
                        tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
                    ci.flags.Clear(eWasHeld);
                    gamespace->SendComponentEvent(kHoloReleasedEvent, compid.actor, compid.componentname);
                }
                else
                {
                    if (!tics->Enabled(ci.touchinteract, eEnableComponent))
                        tics->DeferredEnableComponent(ci.touchinteract, eEnableComponent);
                    newoutput = CMath::FuzzyCmpLE(zdiff, 0.0f, 4.76837158e-07f) ? 0.0f : CMath::Min(zdiff / cd.tracklength, 1.0f);
                    soundcs->DeferredSetGlobalParameter(RAD_SOUND_SYM("R14_Induction_Panel_Output"), newoutput);
                }
            }
            orientation = SR14TouchInteractUtils::CalcBillboardOrientation(kSliderInteractBillboardStyle, finaltrans, playertrans, interactpos,
                                                                           ci.initialtrans.R(), coneangle);
            tcs->DeferredSetLocalRotation(ci.tracktransform, orientation);
            CTransfQ billboardtrans(interactpos, orientation);
            billboardtrans.Prepend(ci.locinitringtrans);
            billboardtrans.T() += billboardtrans.R().LeftMultUnitZ() * zdiff;
            tcs->DeferredSetLocalTransform(ci.ringtransform, billboardtrans);
        }
        else
        {
            if (held)
            {
                playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                playercs->DeferredForceReleaseHeldObject(hplayernavpool, grabbingarm, 0);
            }
            if (tics->Enabled(ci.touchinteract))
                tics->DeferredDisableComponent(ci.touchinteract, eEnableComponent);
        }
        iocs->SetOutput(ci.interactoutput, newoutput);
    }
}
}}
