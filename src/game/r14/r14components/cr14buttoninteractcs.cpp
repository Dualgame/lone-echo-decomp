#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "numerics/c3vector.h"
#include "numerics/cobb.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "game/cgamesavestream.h"
#include "components/cinputcs.h"
#include "components/sactor.h"
#include "game/cncagame.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitButtonInteractCI {
public:
    ::NRadEngine::CAnimationCS * acs;
    ::NRadEngine::CModelCS * mcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitButtonInteractCI) == 16, "sizeof NRadEngine::NRadGame::SInitButtonInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitButtonInteractCI, acs) == 0, "offsetof NRadEngine::NRadGame::SInitButtonInteractCI::acs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitButtonInteractCI, mcs) == 8, "offsetof NRadEngine::NRadGame::SInitButtonInteractCI::mcs");

#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include <float.h>

namespace NRadEngine { namespace NRadGame {
SR14ButtonInteractCI::SR14ButtonInteractCI() : readyscenesetidx(-1), pressedscenesetidx(-1), disabledscenesetidx(-1) {}
}}

namespace NRadEngine { namespace NRadGame {
int SR14ButtonInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle)
{
    s.Copy(buttonstate);
    s.Copy(prevbuttonpos);
    s.Copy(pressmovement);
    s.Copy(pressingarm);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ButtonInteractCS::InitR14ButtonInteractCI(SR14ButtonInteractCI &comp, const SR14ButtonInteractCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    SInitButtonInteractCI *init = static_cast<SInitButtonInteractCI *>(context);
    comp.dataidx = dataidx;
    comp.refpointidx = (unsigned __int64)-1;
    comp.jointidx = 0xffffffff;
    comp.transform.Find(gamespace, compid.actor, kEmptySymbol);
    if (data.AttachToModel()) {
        comp.attachmodel = init->mcs->Component(compid.actor, data.attachmodelname);
        CSymbol64 animcompname = data.attachmodelname;
        if (init->mcs && init->acs && data.attachmodelname == init->mcs->Identity())
            animcompname = init->acs->Identity();
        if (init->acs)
            comp.anim = init->acs->Component(compid.actor, animcompname);
        if (init->mcs->IsComponentValid(comp.attachmodel)) {
            if (data.attachrefpointname != kEmptySymbol) {
                comp.refpointidx = init->mcs->RefPointIndex(comp.attachmodel, data.attachrefpointname);
                if (comp.refpointidx == (unsigned __int64)-1)
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: Refpoint '%s' not found on button actor '%s'", data.attachrefpointname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                    } while (0);
            }
            if (data.attachjointname != kEmptySymbol) {
                comp.jointidx = init->mcs->JointIndex(comp.attachmodel, data.attachjointname);
                comp.parentjointidx = 0xffffffff;
                if (comp.jointidx == 0xffffffff) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: Joint '%s' not found on button actor '%s'", data.attachjointname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                    } while (0);
                } else {
                    if (init->acs && comp.anim.Valid())
                        comp.parentjointidx = init->acs->CurrentPose(comp.anim).Skeleton().JointTree()[comp.jointidx].parent;
                    CTransfQ parentjointtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
                    if (comp.parentjointidx != 0xffffffff)
                        parentjointtrans = init->mcs->ComputeJointToWorldTransfQ(comp.attachmodel, comp.parentjointidx);
                    else
                        parentjointtrans = init->mcs->ComputeLocalToWorldTransfQ(comp.attachmodel);
                    CTransfQ jointtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
                    jointtrans = init->mcs->ComputeJointToWorldTransfQ(comp.attachmodel, comp.jointidx);
                    comp.parenttojoint = jointtrans;
                    comp.parenttojoint.Append(parentjointtrans.Inverse());
                }
            }
        }
        if (!init->mcs->IsComponentValid(comp.attachmodel))
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: AttachToModel requires a valid model component.  Component '%s' not found on button actor '%s'", data.attachmodelname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
            } while (0);
        if (data.UseJointMovement()) {
            if (!init->acs || !init->acs->IsComponentValid(comp.anim))
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: UseJointMovement requires an ncaAnimation component.  ncaAnimation component '%s' not found on button actor '%s'.", animcompname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                } while (0);
            else if (comp.jointidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: UseJointMovement requires a joint.  Joint '%s' not found on button actor '%s'", data.attachjointname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                } while (0);
        }
    } else if (data.UseModelShape()) {
        comp.buttonmodel.Find(gamespace, data.buttonmodel.actor.NodeID(), data.buttonmodel.component);
        comp.buttontransform.Find(gamespace, data.buttonmodel.actor.NodeID(), kEmptySymbol);
        comp.modelpressbox = data.buttonbox;
        CTransfQ modelactorxf = comp.buttontransform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(comp.buttontransform.Component());
        CTransfQ leveltolocal(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (comp.transform.Valid())
            leveltolocal = comp.transform.ComponentSystem<CTransformCS>()->ComputeLevelToLocalTransfQ(comp.transform.Component());
        CModelCS::MT *modelmcs = 0;
        if (comp.buttonmodel.Valid())
            modelmcs = comp.buttonmodel.ComponentSystem<CModelCS>();
        if (comp.modelpressbox.HasZeroVolume() && comp.buttonmodel.Valid()) {
            CBox bounds = modelmcs->LocalAABB(comp.buttonmodel.Component());
            if (bounds.Invalid())
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14buttoninteractcs.cpp", 199, RAD_SYM("RAD:DATA ERROR"), "'%s' / '%s' cannot generate an AABB from the specified model '%s' / '%s'. Maybe the mesh is hidden/missing?", ActorDisplayName(hcomp), data.lookup.name.String(), data.buttonmodel.actor.NodeID().String(), data.buttonmodel.component.String());
            comp.modelpressbox = COBB(bounds, modelactorxf);
            comp.modelpressbox = comp.modelpressbox.Transform(leveltolocal);
        }
        comp.boxtomodel = modelactorxf;
        comp.boxtomodel.Append(leveltolocal);
        comp.boxtomodel.Append(comp.modelpressbox.TransfQ().Inverse());
        if (data.readysceneset != kEmptySymbol && comp.buttonmodel.Valid()) {
            comp.readyscenesetidx = modelmcs->LookupSceneSetSet(comp.buttonmodel.Component(), data.readysceneset);
            if (comp.readyscenesetidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: Scene set '%s' not found on button actor '%s'", data.readysceneset.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                } while (0);
        }
        if (data.pressedsceneset != kEmptySymbol && comp.buttonmodel.Valid()) {
            comp.pressedscenesetidx = modelmcs->LookupSceneSetSet(comp.buttonmodel.Component(), data.pressedsceneset);
            if (comp.pressedscenesetidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: Scene set '%s' not found on button actor '%s'", data.pressedsceneset.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                } while (0);
        }
        if (data.disabledsceneset != kEmptySymbol && comp.buttonmodel.Valid()) {
            comp.disabledscenesetidx = modelmcs->LookupSceneSetSet(comp.buttonmodel.Component(), data.disabledsceneset);
            if (comp.disabledscenesetidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ButtonInteract: Scene set '%s' not found on button actor '%s'", data.disabledsceneset.String(), gamespace->ActorDisplayName(data.lookup.actorid));
                } while (0);
        }
    }
    comp.pressbox = CBox(data.triggerminbounds, data.triggermaxbounds);
    comp.buttonstate = SR14ButtonInteractCI::eInactive;
    comp.prevbuttonpos = C3Vector::zero;
    comp.pressmovement = 0.0f;
    comp.pressingarm = 0;
    comp.fullydepressed = 0;
    comp.pressvelocity = 0.0f;
    comp.debugcolor = data.initialdebugcolor;
    comp.hself = hcomp;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ButtonInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14ButtonInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14ButtonInteractCS::CalcCurrentPressBox(SCompactPoolHandle hcomponent, const CTransfQ &tolevel, COBB &pressboxout, C3Vector &pressdirout)
{
    SR14ButtonInteractCI &comp = components.Get(hcomponent);
    const SR14ButtonInteractCD::SProperties &data = (*datatable)[comp.dataidx];
    CModelCS::MT *modelcs = gamespace->FindComponentSystemMT<CModelCS>();
    if (data.UseModelShape()) {
        pressdirout = data.buttonboxpushtransform.R().LeftMultUnitZ() * -1.0f;
        pressboxout = comp.modelpressbox;
        if (comp.transform.Valid()) {
            CTransfQ transform = comp.transform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(comp.transform.Component());
            pressboxout = pressboxout.Transform(transform);
            pressdirout = pressdirout * transform.R();
        }
    } else if (data.AttachToModel()) {
        CTransfQ buttontrans(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (modelcs && modelcs->IsComponentValid(comp.attachmodel)) {
            if (comp.jointidx != 0xffffffff) {
                CTransfQ parentjointtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
                if (comp.parentjointidx != 0xffffffff)
                    parentjointtrans = modelcs->ComputeJointToWorldTransfQ(comp.attachmodel, comp.parentjointidx);
                else
                    parentjointtrans = modelcs->ComputeLocalToWorldTransfQ(comp.attachmodel);
                buttontrans = comp.parenttojoint;
                buttontrans.Append(parentjointtrans);
            } else if (comp.refpointidx != (unsigned __int64)-1) {
                buttontrans = modelcs->ComputeRefPointToWorldTransfQ(comp.attachmodel, comp.refpointidx);
            } else {
                buttontrans = modelcs->ComputeLocalToWorldTransfQ(comp.attachmodel);
            }
            buttontrans.Append(tolevel);
            buttontrans.T() += data.modelattachoffset * buttontrans.R();
        }
        pressdirout = data.modelattachpushdir * -1.0f;
        pressdirout = pressdirout * buttontrans.R();
        pressboxout = COBB(comp.pressbox, buttontrans);
    } else {
        pressdirout = data.buttonboxpushtransform.R().LeftMultUnitZ() * -1.0f;
        pressboxout = data.buttonbox;
        if (comp.transform.Valid()) {
            CTransfQ transform = comp.transform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(comp.transform.Component());
            pressboxout = pressboxout.Transform(transform);
            pressdirout = pressdirout * transform.R();
        }
    }
}
}
}

namespace NRadEngine {
extern const float kButtonReleaseUpDistThreshold;
namespace NRadGame {
void CR14ButtonInteractCS::CalcCurrentReleaseBox(SCompactPoolHandle hcomponent, const COBB &pressbuttonobb, const C3Vector &pressdir, COBB &releaseboxout)
{
    const SR14ButtonInteractCD::SProperties &data = (*datatable)[components.Get(hcomponent).dataidx];
    C3Vector localpressdir = pressdir * pressbuttonobb.ori.Inverse();
    releaseboxout = pressbuttonobb;
    localpressdir.x = CMath::Abs(localpressdir.x);
    localpressdir.y = CMath::Abs(localpressdir.y);
    localpressdir.z = CMath::Abs(localpressdir.z);
    const unsigned int needspress = data.requiredpressdistance > 9.53674316e-7f;
    float upmargin = 0.0f;
    if (!needspress)
        upmargin = kButtonReleaseUpDistThreshold;
    float extrareleasedistance = data.releasedownmargin;
    extrareleasedistance += data.maxpressdistance;
    extrareleasedistance += upmargin;
    releaseboxout.halfdims += localpressdir.Normalized() * extrareleasedistance * 0.5f;
    releaseboxout.Translate((extrareleasedistance * 0.5f - upmargin) * pressdir.Normalized());
    const C3Vector sidedir = C3Vector(1.0f, 1.0f, 1.0f) - localpressdir;
    releaseboxout.halfdims += sidedir * data.releasesidemargin * 0.5f;
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14ButtonInteractCS::UpdateClosestGrabbableButton(SCompactPoolHandle button, const COBB &pressbuttonobb, const C3Vector &rightindexpos, const C3Vector &leftindexpos) {
    float halfdimsmag = pressbuttonobb.halfdims.Mag();

    float distanceestimateright = (pressbuttonobb.center - rightindexpos).Mag() - halfdimsmag;
    if (distanceestimateright < closestgrabbabledistance[1]) {
        float actualdistanceright = 0.0f;
        if (!pressbuttonobb.Encloses(rightindexpos)) {
            C3Vector closestptright = pressbuttonobb.ClosestSurfacePointTo(rightindexpos);
            actualdistanceright = (closestptright - rightindexpos).Mag();
        }
        if (actualdistanceright < closestgrabbabledistance[1]) {
            hclosestgrabbablebutton[1] = button;
            closestgrabbabledistance[1] = actualdistanceright;
        }
    }

    float distanceestimateleft = (pressbuttonobb.center - leftindexpos).Mag() - halfdimsmag;
    if (distanceestimateleft < closestgrabbabledistance[0]) {
        float actualdistanceleft = 0.0f;
        if (!pressbuttonobb.Encloses(leftindexpos)) {
            C3Vector closestptleft = pressbuttonobb.ClosestSurfacePointTo(leftindexpos);
            actualdistanceleft = (closestptleft - leftindexpos).Mag();
        }
        if (actualdistanceleft < closestgrabbabledistance[0]) {
            hclosestgrabbablebutton[0] = button;
            closestgrabbabledistance[0] = actualdistanceleft;
        }
    }
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14ButtonInteractCS::InvalidateClosestGrabbableButton()
{
    closestgrabbabledistance[0] = FLT_MAX;
    closestgrabbabledistance[1] = FLT_MAX;
    hclosestgrabbablebutton[0].Invalidate();
    hclosestgrabbablebutton[1].Invalidate();
}
}}

namespace NRadEngine {
NRadGame::CR14ButtonInteractCS::CR14ButtonInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), leftpressvol(C3Vector::zero, 0.0f), rightpressvol(C3Vector::zero, 0.0f)
{
}
}

namespace NRadEngine { namespace NRadGame {
CR14ButtonInteractCS::~CR14ButtonInteractCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ButtonInteractCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitButtonInteractCI init;
    init.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14ButtonInteractCS::InitR14ButtonInteractCI, &init));
    prevfingerpos[0] = C3Vector::zero;
    prevfingerpos[1] = C3Vector::zero;
    InvalidateClosestGrabbableButton();
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14ButtonInteractCS::Finalize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    playercshandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CTableXT<SInputActionData> actions(CMemParmsT<unsigned __int64>(1, 0, CMemoryContext::CurrentPtr()));
    actions.Grow();
    SInputActionData &action = actions.GetLast();
    action.action = RAD_SYM("GamepadActivate");
    action.holdtime = 0;
    action.userange = 0;
    action.bindings.Grow();
    SInputBindingData &binding = action.bindings.GetLast();
    binding.devicetype = RAD_SYM("Gamepad");
    binding.input = RAD_SYM("FaceButton3");
    CInputCS::MT *inputcs = inputhandle.ComponentSystem<CInputCS>();
    inputcs->GetST()->BindInputs(inputhandle.Component(), (unsigned __int64)this, actions, 0);
    gamepadactivateinput = 0;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {

int CR14ButtonInteractCS::RemoveReferences()
{
    CComponentHandle<CInputCS> *h = &inputhandle;
    if (h->Valid()) {
        CInputCS *input = h->ComponentSystem<CInputCS>();
        SCompactPoolHandle component = h->comp;
        if (h->transerable) {
            CInputCS *current = h->ComponentSystem<CInputCS>();
            if (current) {
                SActorGUID guid = h->game->CurrentActorGUID(SActorGUID(h->gamespace, h->actor));
                component = current->Component(guid.actor, h->compname);
            }
        }
        input->ClearAllBindingsForUser(component, (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}

}}

namespace NRadEngine { namespace NRadGame {
int CR14ButtonInteractCS::Shutdown() {
    components.Shutdown();
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const float kButtonFingerTipRadius;
extern const float kButtonStartDownDistThreshold;
namespace NRadGame {
static float kNoTouchMaxButtonPressDistance = 1.0f;
static float kNoTouchMaxButtonPressAngle = 45.0f;
void CR14ButtonInteractCS::Update()
{
    const CClock *clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    CTransfQ tolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(tolevel);
    CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    C3Vector rightindexpos = playercs->FinalRightIndexFingerTip(hplayernavpool) * tolevel;
    C3Vector leftindexpos = playercs->FinalLeftIndexFingerTip(hplayernavpool) * tolevel;
    C3Vector leftindexdelta = leftindexpos - prevfingerpos[0];
    C3Vector rightindexdelta = rightindexpos - prevfingerpos[1];
    leftpressvol = CSphere(leftindexpos, kButtonFingerTipRadius);
    rightpressvol = CSphere(rightindexpos, kButtonFingerTipRadius);
    CAnimationCS::MT *acs = gamespace->FindComponentSystemMT<CAnimationCS>();
    unsigned int usetouch = CGlobal<CR14Game>(0)->UseTouchControls();
    InvalidateClosestGrabbableButton();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14ButtonInteractCI &comp = components.entries[i];
        SR14ButtonInteractCD::SProperties &data = (*datatable)[comp.dataidx];
        C3Vector pressdir(0.0f);
        COBB &pressbuttonobb = comp.pressbuttonobb;
        CalcCurrentPressBox(comp.hself, tolevel, pressbuttonobb, pressdir);
        COBB &releaseobb = comp.releasebuttonobb;
        CalcCurrentReleaseBox(comp.hself, pressbuttonobb, pressdir, releaseobb);
        C3Vector buttondelta = pressbuttonobb.Center() - comp.prevbuttonpos;
        comp.prevbuttonpos = pressbuttonobb.Center();
        if (usetouch && !data.ControllerOnly()) {
            unsigned int pressdistrequired = data.requiredpressdistance > 9.53674316e-7f;
            if (comp.buttonstate == SR14ButtonInteractCI::eInactive) {
                unsigned int leftpressing = pressbuttonobb.Intersects(leftpressvol);
                unsigned int rightpressing = pressbuttonobb.Intersects(rightpressvol);
                if (pressdistrequired && (leftpressing || rightpressing)) {
                    C3Vector indexdelta = rightpressing ? rightindexdelta : leftindexdelta;
                    C3Vector relativedelta = indexdelta - buttondelta;
                    float deltaang = 0.0f;
                    if (relativedelta.Mag() > 1.90734863e-6f) {
                        deltaang = C3Vector::AngleBetween(relativedelta.Normalized(), pressdir);
                        deltaang = CMath::Abs(deltaang);
                    }
                    if (deltaang < data.requiredpressangle) {
                        comp.pressingarm = rightpressing ? 1u : 0u;
                        comp.pressmovement = kButtonStartDownDistThreshold * -1.0f;
                        comp.buttonstate = SR14ButtonInteractCI::eReleased;
                    } else {
                        leftpressing = rightpressing = 0;
                    }
                }
                if (comp.buttonstate == SR14ButtonInteractCI::eInactive) {
                    if (leftpressing || rightpressing) {
                        comp.pressingarm = rightpressing ? 1u : 0u;
                        comp.buttonstate = SR14ButtonInteractCI::ePressStarted;
                        EmitOnPressStarted(comp.hself);
                        if (data.pressstartedevent != kEmptySymbol)
                            gamespace->SendComponentEvent(data.pressstartedevent, SActor(data.lookup.actorid), data.lookup.name);
                    }
                    comp.pressmovement = 0.0f;
                }
            }
            if (comp.buttonstate == SR14ButtonInteractCI::eReleased && comp.pressmovement >= 0.0f) {
                comp.buttonstate = SR14ButtonInteractCI::ePressStarted;
                EmitOnPressStarted(comp.hself);
                if (data.pressstartedevent != kEmptySymbol)
                    gamespace->SendComponentEvent(data.pressstartedevent, SActor(data.lookup.actorid), data.lookup.name);
            }
            if (comp.buttonstate > SR14ButtonInteractCI::eInactive) {
                unsigned int rightarm = comp.pressingarm == 1;
                if (pressdistrequired) {
                    C3Vector indexdelta = rightarm ? rightindexdelta : leftindexdelta;
                    comp.pressmovement += indexdelta.Dot(pressdir);
                    comp.pressmovement -= buttondelta.Dot(pressdir);
                }
                unsigned int liftedup = pressdistrequired && comp.pressmovement <= kButtonReleaseUpDistThreshold * -1.0f;
                unsigned int released = (rightarm && !releaseobb.Intersects(rightpressvol)) || (!rightarm && !releaseobb.Intersects(leftpressvol));
                if (released) {
                    if (comp.buttonstate != SR14ButtonInteractCI::eReleased) {
                        EmitOnRelease(comp.hself);
                        gamespace->SendComponentEvent(data.releasedevent, SActor(data.lookup.actorid), data.lookup.name);
                    }
                    comp.buttonstate = SR14ButtonInteractCI::eInactive;
                } else if (liftedup) {
                    if (comp.buttonstate != SR14ButtonInteractCI::eReleased) {
                        comp.buttonstate = SR14ButtonInteractCI::eReleased;
                        EmitOnRelease(comp.hself);
                        gamespace->SendComponentEvent(data.releasedevent, SActor(data.lookup.actorid), data.lookup.name);
                    }
                    comp.pressmovement = kButtonStartDownDistThreshold * -1.0f;
                }
            }
            if (comp.buttonstate == SR14ButtonInteractCI::ePressStarted && (!pressdistrequired || comp.pressmovement > data.requiredpressdistance)) {
                comp.buttonstate = SR14ButtonInteractCI::eHeld;
                EmitOnPress(comp.hself);
                gamespace->SendComponentEvent(data.pressedevent, SActor(data.lookup.actorid), data.lookup.name);
                if (data.LockDownWhenPressed())
                    comp.buttonstate = SR14ButtonInteractCI::eLockedDown;
            }
            if (pressdistrequired && !comp.fullydepressed && (comp.buttonstate == SR14ButtonInteractCI::ePressStarted || comp.buttonstate == SR14ButtonInteractCI::eHeld)) {
                unsigned int rightarm = comp.pressingarm == 1;
                C3Vector indexdelta = rightarm ? rightindexdelta : leftindexdelta;
                float deltamovement = indexdelta.Dot(pressdir);
                deltamovement -= buttondelta.Dot(pressdir);
                comp.pressvelocity = CMath::Abs(deltamovement / dt);
            } else {
                comp.pressvelocity = 0.0f;
            }
            if (pressdistrequired) {
                if (!comp.fullydepressed && comp.pressmovement > data.maxpressdistance) {
                    comp.fullydepressed = 1;
                    EmitOnFullyDepressed(comp.hself);
                    if (data.fullydepressedevent != kEmptySymbol)
                        gamespace->SendComponentEvent(data.fullydepressedevent, SActor(data.lookup.actorid), data.lookup.name);
                } else if (comp.fullydepressed && comp.pressmovement < data.maxpressdistance - kButtonReleaseUpDistThreshold) {
                    comp.fullydepressed = 0;
                }
            }
            if (comp.buttonstate == SR14ButtonInteractCI::eLockedDown)
                comp.pressmovement = data.requiredpressdistance;
            float clampedmovement = CMath::Clamp<float>(comp.pressmovement, 0.0f, data.maxpressdistance);
            COBB &drawnpressbox = comp.drawnpressobb;
            drawnpressbox = pressbuttonobb;
            drawnpressbox.Translate(clampedmovement * pressdir);
            if (comp.buttontransform.Valid()) {
                CTransfQ leveltoparent = comp.buttontransform.ComponentSystem<CTransformCS>()->ComputeLevelToParentTransfQ(comp.buttontransform.Component());
                CTransfQ localboxtrans = drawnpressbox.TransfQ();
                localboxtrans.Append(leveltoparent);
                CTransfQ localmodeltrans = comp.boxtomodel;
                localmodeltrans.Append(localboxtrans);
                comp.buttontransform.ComponentSystem<CTransformCS>()->DeferredSetLocalTransform(comp.buttontransform.Component(), localmodeltrans);
            } else if (data.UseJointMovement() && comp.jointidx != 0xffffffff && acs && acs->IsComponentValid(comp.anim)) {
                CTransfQ parentjointtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
                if (comp.parentjointidx != 0xffffffff)
                    parentjointtrans = acs->Joint(comp.anim, comp.parentjointidx);
                CTransfQ jointtrans = comp.parenttojoint;
                jointtrans.Append(parentjointtrans);
                CTransfQ newtrans(data.modelattachpushdir * -1.0f * clampedmovement, CQuaternion(), 1.0f);
                newtrans.Append(jointtrans);
                acs->DeferredSetJoint(comp.anim, comp.jointidx, newtrans);
            }
            if (data.NearGrabbableSurface()) {
                unsigned int active = comp.buttonstate == SR14ButtonInteractCI::ePressStarted || comp.buttonstate == SR14ButtonInteractCI::eHeld;
                COBB closestobb = active ? releaseobb : drawnpressbox;
                UpdateClosestGrabbableButton(comp.hself, closestobb, rightindexpos, leftindexpos);
            }
        } else if (!data.TouchOnly()) {
            C3Vector position = pressbuttonobb.Center();
            CTransfQS playertrans = playercs->FinalTransform(hplayernavpool);
            playertrans.Append(tolevel);
            C34Matrix mat(playertrans);
            C3Vector lookdir = mat.Row2().Normalized();
            C3Vector tobutton = position - playertrans.T();
            float tobuttondotlookdir = tobutton.Dot(lookdir);
            unsigned int withindistance = tobuttondotlookdir <= kNoTouchMaxButtonPressDistance;
            float cosmaxangle = CMath::Cos(0.0174532924f * kNoTouchMaxButtonPressAngle);
            unsigned int withinangle = tobuttondotlookdir > 0.0f && tobuttondotlookdir / tobutton.Mag() >= cosmaxangle;
            comp.canactivate = withindistance && withinangle;
            if (comp.canactivate) {
                unsigned int activatepressed = inputhandle.ComponentSystem<CInputCS>()->Pressed(inputhandle.Component(), (unsigned __int64)this, gamepadactivateinput, 0);
                if (activatepressed) {
                    EmitOnPress(comp.hself);
                    comp.buttonstate = SR14ButtonInteractCI::eHeld;
                    gamespace->SendComponentEvent(data.pressedevent, SActor(data.lookup.actorid), data.lookup.name);
                } else {
                    comp.buttonstate = SR14ButtonInteractCI::eInactive;
                }
            } else {
                comp.buttonstate = SR14ButtonInteractCI::eInactive;
            }
        }
        if (data.UseModelShape() && comp.buttonmodel.Valid()) {
            CLocalComponentHandle<CModelCS> &model = comp.buttonmodel;
            switch (comp.buttonstate) {
            case SR14ButtonInteractCI::eInactive:
            case SR14ButtonInteractCI::eReleased:
                if (comp.readyscenesetidx != 0xffffffff)
                    model.ComponentSystem<CModelCS>()->DeferredActivateSceneSet(model.Component(), comp.readyscenesetidx, 0, 0xffffffff);
                if (comp.pressedscenesetidx != 0xffffffff)
                    model.ComponentSystem<CModelCS>()->DeferredDeactivateSceneSet(model.Component(), comp.pressedscenesetidx, 0, 0xffffffff);
                break;
            case SR14ButtonInteractCI::eLockedDown:
            case SR14ButtonInteractCI::ePressStarted:
            case SR14ButtonInteractCI::eHeld:
                if (comp.readyscenesetidx != 0xffffffff)
                    model.ComponentSystem<CModelCS>()->DeferredDeactivateSceneSet(model.Component(), comp.readyscenesetidx, 0, 0xffffffff);
                if (comp.pressedscenesetidx != 0xffffffff)
                    model.ComponentSystem<CModelCS>()->DeferredActivateSceneSet(model.Component(), comp.pressedscenesetidx, 0, 0xffffffff);
                break;
            }
        }
    }
    prevfingerpos[0] = leftindexpos;
    prevfingerpos[1] = rightindexpos;
}
}
}

namespace NRadEngine { namespace NRadGame {
float CR14ButtonInteractCS::MaxPressDistancePercent(SCompactPoolHandle cmpt) const {
    const SR14ButtonInteractCI &ci = components.Get(cmpt);
    const SR14ButtonInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.maxpressdistance < 4.76837158e-7f)
        return 1.0f;
    return CMath::Clamp(ci.pressmovement, 0.0f, cd.maxpressdistance) / cd.maxpressdistance;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14ButtonInteractCS::RequiredPressDistancePercent(SCompactPoolHandle cmpt) const {
    const SR14ButtonInteractCI &ci = components.Get(cmpt);
    const SR14ButtonInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.requiredpressdistance < 4.76837158e-7f)
        return 1.0f;
    return CMath::Clamp(ci.pressmovement, 0.0f, cd.requiredpressdistance) / cd.requiredpressdistance;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14ButtonInteractCS::PressVelocity(SCompactPoolHandle cmpt) const {
    const SR14ButtonInteractCI &ci = components.Get(cmpt);
    const SR14ButtonInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.maxpressdistance < 4.76837158e-7f)
        return 0.0f;
    return ci.pressvelocity;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14ButtonInteractCS::PressMovement(SCompactPoolHandle cmpt) const {
    const SR14ButtonInteractCI &ci = components.Get(cmpt);
    const SR14ButtonInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.maxpressdistance < 4.76837158e-7f)
        return 0.0f;
    return CMath::Clamp(ci.pressmovement, 0.0f, cd.maxpressdistance);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14ButtonInteractCS::PressingArm(SCompactPoolHandle cmpt) const { return components.Get(cmpt).pressingarm; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14ButtonInteractCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    SR14ButtonInteractCI& ci = components.Get(hcomp);
    const SR14ButtonInteractCD::SProperties& cd = (*datatable)[ci.dataidx];
    ci.buttonstate = SR14ButtonInteractCI::eInactive;
    ci.pressmovement = 0.f;
    ci.fullydepressed = 0;
    ci.pressvelocity = 0.f;
    SetLockedDown(hcomp,0);
    if (cd.UseModelShape() && ci.buttonmodel.Valid()) {
        CLocalComponentHandle<CModelCS>& model = ci.buttonmodel;
        if (ci.disabledscenesetidx != 0xffffffff)
            model.compsys->DeferredDeactivateSceneSet(model.Component(), ci.disabledscenesetidx, 0, 0xffffffff);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ButtonInteractCS::OnComponentDisabled(SCompactPoolHandle component) {
    SR14ButtonInteractCI &ci = components.Get(component);
    if ((*datatable)[ci.dataidx].UseModelShape() && ci.buttonmodel.Valid()) {
        CLocalComponentHandle<CModelCS> &model = ci.buttonmodel;
        if (ci.disabledscenesetidx != 0xffffffff)
            model.compsys->DeferredActivateSceneSet(model.Component(), ci.disabledscenesetidx, 0, 0xffffffff);
        if (ci.readyscenesetidx != 0xffffffff)
            model.compsys->DeferredDeactivateSceneSet(model.Component(), ci.readyscenesetidx, 0, 0xffffffff);
        if (ci.pressedscenesetidx != 0xffffffff)
            model.compsys->DeferredDeactivateSceneSet(model.Component(), ci.pressedscenesetidx, 0, 0xffffffff);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ButtonInteractCS::ClosestGrabbableButton(EArm arm, SCompactPoolHandle &button, float &distance) const
{
    if (hclosestgrabbablebutton[arm].Valid()) {
        button = hclosestgrabbablebutton[arm];
        distance = closestgrabbabledistance[arm];
        return 1;
    } else {
        button.Invalidate();
        distance = FLT_MAX;
        return 0;
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14ButtonInteractCS::ClosestGrabbableButtonGlobal(EArm arm, CncaGameSpace::MT *gs, SCompactPoolHandle &buttonout, float &distanceout)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14ButtonInteractCS::MT *> buttoncstable(mparms);
    gs->GlobalFindComponentSystemMT<CR14ButtonInteractCS>(&buttoncstable);
    buttonout.Invalidate();
    distanceout = FLT_MAX;
    for (unsigned __int64 i = 0, iused = buttoncstable.Used(); i < iused; ++i) {
        SCompactPoolHandle currbutton;
        float currdistance = FLT_MAX;
        if (buttoncstable[i]->ClosestGrabbableButton(arm, currbutton, currdistance) && currdistance < distanceout) {
            distanceout = currdistance;
            buttonout = currbutton;
        }
    }
    return buttonout.Valid();
}
}
}
