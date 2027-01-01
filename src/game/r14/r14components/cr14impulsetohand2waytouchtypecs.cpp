#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/physics/cphzone.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <math.h>
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHand2WayTouchTypeCS::InitImpulseToHand2WayTouchTypeCI(SR14ImpulseToHand2WayTouchTypeCI &ci, const SR14ImpulseToHand2WayTouchTypeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    SActor actor(cd.lookup.actorid);
    ci.touchinteract.Find(gamespace, actor, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14impulsetohand2waytouchtypecs.cpp", 44, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14ImpulseToHand2WayTouchType", gamespace->ActorDisplayName(cd.lookup.actorid));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14ImpulseToHand2WayTouchTypeCS::CR14ImpulseToHand2WayTouchTypeCS(const CComponentSystemInit &init) : CComponentSystem(init), constraintid((unsigned __int64)-1), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14ImpulseToHand2WayTouchTypeCS::~CR14ImpulseToHand2WayTouchTypeCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHand2WayTouchTypeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14ImpulseToHand2WayTouchTypeCS::InitImpulseToHand2WayTouchTypeCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHand2WayTouchTypeCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHand2WayTouchTypeCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2WayTouchTypeCS::OnComponentEnabled(SCompactPoolHandle hpool)
{
    SR14ImpulseToHand2WayTouchTypeCI &ci = components.Get(hpool);
    ci.touchinteract.compsys->EnableDefaultUpdate(ci.touchinteract.Component(), 0, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ImpulseToHand2WayTouchTypeCS::OnComponentDisabled(SCompactPoolHandle hpool) {
    NRadGame::SR14ImpulseToHand2WayTouchTypeCI &ci = components.Get(hpool);
    ci.touchinteract.ComponentSystem<NRadGame::CR14TouchInteractCS>()->GetST()->EnableDefaultUpdate(ci.touchinteract.Component(), 1, 0);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2WayTouchTypeCS::Constraint(SCompactPoolHandle handle, unsigned __int64 iter, unsigned __int64 itercount, unsigned int prepass, SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock, SR14ConstraintUtils::SGrabConstraintState &constraintstate, SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody)
{
    SR14ImpulseToHand2WayTouchTypeCI &ci = components.Get(handle);
    if (!Enabled(handle))
        return;
    EArm arm = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? eLeftArm : eRightArm;
    unsigned int contested = SR14ConstraintUtils::SimpleContestedGrabTest(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), ci.lastgrabbedpos, 0.001f);
    playerdata.UpdateContested(arm, prepass, contested, gamespace);
    body.GoToDynamicFromFixed();
    unsigned int movehand = !prepass && constraintstate.canmoveplayer;
    unsigned int moveobject = !prepass && playerdata.handflags[constraintstate.grabbingarm].False(4);
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    float playermass = playerdata.mass;
    float bodymass = INFINITY == constraintstate.overrideplayermassratio ? body.Mass() : playermass / constraintstate.overrideplayermassratio;
    float playerweight = playermass / (playermass + bodymass);
    C3Vector ghostpos = constraintstate.ghosthandxform[arm].T() - constraintstate.latestattachtohandworld[arm];
    C3Vector attachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), 0);
    C3Vector newgrabpos = attachgrabpos + (ghostpos - attachgrabpos) * playerweight;
    if (movehand && constraintstate.canmoveplayer)
    {
        CTransfQ newhandtrans(newgrabpos + constraintstate.latestattachtohandworld[arm], playerdata.handori[constraintstate.grabbingarm]);
        handbody.Project(newhandtrans);
        playerdata.UpdateContested(arm, prepass, 1, gamespace);
    }
    if (moveobject)
    {
        C3Vector moveamt = newgrabpos - attachgrabpos;
        CTransfQ target = body.Frame(0);
        target.SetT(target.T() + moveamt);
        body.Project(target);
    }
    body.GoToFixedFromDynamic();
    ci.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), 1);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ImpulseToHand2WayTouchTypeCS::AppliesHandRotation(SCompactPoolHandle hnd) { return (*datatable)[components.Get(hnd).dataidx].applyhandrotation; }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2WayTouchTypeCS::Update()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i)
    {
        SR14ImpulseToHand2WayTouchTypeCI &ci = components.entries[i];
        const SR14ImpulseToHand2WayTouchTypeCD::SProperties &cd = (*datatable)[ci.dataidx];
        CR14TouchInteractCS::MT *tics = ci.touchinteract.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle ticomp = ci.touchinteract.Component();
        if (!tics->Held(ticomp) || !cd.applyhandrotation)
            continue;
        if (tics->GrabbedByArm(ticomp, eLeftArm) && tics->GrabbedByArm(ticomp, eRightArm))
            continue;
        EArm grabbingarm = tics->GrabbedByArm(ticomp, eLeftArm) ? eLeftArm : eRightArm;
        CTransfQ handtrans = tics->HandWorldTransform(ticomp, grabbingarm);
        CTransfQ handwithoffsets(handtrans.T() - tics->LatestAttachToHandWorld(ticomp, grabbingarm), handtrans.R() * tics->LatestAttachToHandWorldRotation(ticomp, grabbingarm).Inverse());
        CTransfQ target = CTransfQ::Combine(tics->AttachObjectToHandTransform(ticomp, grabbingarm), handwithoffsets);
        CLocalComponentHandle<CTransformCS> trans;
        trans.Find(ci.touchinteract, kEmptySymbol);
        RAD_ASSERT(trans.Valid());
        CTransformCS::MT *transformcs = trans.ComponentSystem<CTransformCS>();
        SCompactPoolHandle transformcomp = trans.Component();
        CLocalComponentHandle<CPhysicsCS> phys;
        phys.Find(trans, kEmptySymbol);
        RAD_ASSERT(phys.Valid());
        CTransfQ curworld = transformcs->ComputeLocalToWorldTransfQ(transformcomp);
        CTransfQ worldtoparent = transformcs->ComputeWorldToParentTransfQ(transformcomp);
        float pct = cd.handrotscalingfactor;
        float idt = GameSpaceClock()->InverseDelta();
        CQuaternion tgtori = CQuaternion::Slerp(pct, curworld.R(), target.R());
        CPhBody *heldbody = tics->PhBody(ticomp);
        if (heldbody) {
            heldbody->ItemZone().MTLock();
            CQuaternion curori = heldbody->OrientImmediate();
            CQuaternion delta = tgtori * curori.Inverse();
            C3Vector angleaxisdelta(0.0f);
            delta.ToAngleAxis(angleaxisdelta);
            C3Vector angvel = angleaxisdelta * idt;
            float maxangvel = cd.maxhandrotvel;
            if (angvel.Mag() > maxangvel)
                angvel = angvel.Normalized() * maxangvel;
            heldbody->SetAngularVelocity(angvel);
            heldbody->ItemZone().MTUnlock();
        } else {
            CQuaternion tgtorilocal = worldtoparent.R() * tgtori;
            CQuaternion localdelta = tgtorilocal * transformcs->LocalRotation(transformcomp).Inverse();
            C3Vector angleaxisdelta(0.0f);
            localdelta.ToAngleAxis(angleaxisdelta);
            C3Vector angvellocal = angleaxisdelta * idt;
            float maxangvel = cd.maxhandrotvel;
            if (angvellocal.Mag() > maxangvel)
                angvellocal = angvellocal.Normalized() * maxangvel;
            phys.ComponentSystem<CPhysicsCS>()->DeferredSetLocalAngularVelocity(phys.Component(), angvellocal);
        }
    }
}
}
}
