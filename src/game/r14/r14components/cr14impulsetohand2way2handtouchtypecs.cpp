#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "components/ccomponentsystem.h"
#include "containers/ccompactpool.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <math.h>
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHand2Way2HandTouchTypeCS::InitImpulseToHand2Way2HandTouchTypeCI(SR14ImpulseToHand2Way2HandTouchTypeCI &ci, const SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    SActor actor(cd.lookup.actorid);
    ci.touchinteract.Find(gamespace, actor, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.cpp", 44, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14ImpulseToHand2Way2HandTouchType", gamespace->ActorDisplayName(cd.lookup.actorid));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14ImpulseToHand2Way2HandTouchTypeCS::CR14ImpulseToHand2Way2HandTouchTypeCS(const CComponentSystemInit &init)
    : CComponentSystem(init), constraintid(0xffffffffffffffffull), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14ImpulseToHand2Way2HandTouchTypeCS::~CR14ImpulseToHand2Way2HandTouchTypeCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHand2Way2HandTouchTypeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14ImpulseToHand2Way2HandTouchTypeCS::InitImpulseToHand2Way2HandTouchTypeCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHand2Way2HandTouchTypeCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHand2Way2HandTouchTypeCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::OnComponentEnabled(NRadEngine::SCompactPoolHandle hpool)
{
    NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI &ci = components.Get(hpool);
    NRadEngine::NRadGame::SR14TouchInteractCI &ti = ci.touchinteract.compsys->components.Get(ci.touchinteract.Component());
    ti.flags.SetTo(0x4, 0);
    ti.flags.SetTo(0x40, 0);
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2Way2HandTouchTypeCS::OnComponentDisabled(SCompactPoolHandle hpool)
{
    SR14ImpulseToHand2Way2HandTouchTypeCI &ci = components.Get(hpool);
    ci.touchinteract.compsys->EnableDefaultUpdate(ci.touchinteract.Component(), 1, 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2Way2HandTouchTypeCS::Constraint(CR14GameplayConstraintSolver &solver, SCompactPoolHandle handle, unsigned __int64 iter, unsigned __int64 itercount, unsigned int prepass, SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock, SR14ConstraintUtils::SGrabConstraintState &constraintstate, SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &lefthandbody, SR14ConstraintUtils::CBodyLock &righthandbody)
{
    SR14ImpulseToHand2Way2HandTouchTypeCI &ci = components.Get(handle);
    if (!Enabled(handle))
        return;
    SR14ConstraintUtils::CBodyLock playerbody(&solver, playerdata.headbody.Id());
    unsigned int contested = SR14ConstraintUtils::SimpleContestedGrabTest(body, CTransfQ(constraintstate.attachgraboffsetlocal[eLeftArm]), ci.lastgrabbedpos[eLeftArm], 0.005f);
    if (iter < 2)
        contested = 0;
    const float playermass = playerdata.mass;
    float bodymass = INFINITY == constraintstate.overrideplayermassratio ? body.Mass() : playermass / constraintstate.overrideplayermassratio;
    float playerweight = playermass / (playermass + bodymass);
    float bodyweight = bodymass / (playermass + bodymass);
    if (contested)
    {
        playerweight = 0.0f;
        bodyweight = 1.0f;
    }
    C3Vector combeforemove = playerbody.Frame(0).T() * playerweight + body.Frame(0).T() * bodyweight;
    C3Vector bodypos = body.Frame(0).T();
    if (!contested)
    {
        C3Vector leftattachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[eLeftArm]), 0);
        C3Vector rightattachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[eRightArm]), 0);
        C3Vector attachcenter = leftattachgrabpos + (rightattachgrabpos - leftattachgrabpos) * 0.5f;
        C3Vector rightghostpos = constraintstate.ghosthandxform[eRightArm].T() - constraintstate.latestattachtohandworld[eRightArm];
        C3Vector leftghostpos = constraintstate.ghosthandxform[eLeftArm].T() - constraintstate.latestattachtohandworld[eLeftArm];
        C3Vector ghostcenter = leftghostpos + (rightghostpos - leftghostpos) * 0.5f;
        C3Vector tocenter = ghostcenter - attachcenter;
        C3Vector newcenter = attachcenter + tocenter * playerweight;
        C3Vector moveamt = newcenter - attachcenter;
        {
            CTransfQ target = body.Frame(0);
            target.SetT(target.T() + moveamt);
            body.Project(target);
        }
        C3Vector weightedplayertarget = (combeforemove - body.Frame(0).T() * bodyweight) / playerweight;
        playerbody.Project(CTransfQ(weightedplayertarget, playerbody.Frame(0).R()));
    }
    else
    {
        C3Vector playeroffset = playerbody.Frame(0).T() - bodypos;
        CTransfQ playertarget(body.Frame(0).T() + playeroffset, playerbody.Frame(0).R());
        playerbody.Project(playertarget);
    }
    playerdata.UpdateContested(eLeftArm, prepass, 1, gamespace);
    playerdata.UpdateContested(eRightArm, prepass, 1, gamespace);
    ci.lastgrabbedpos[eLeftArm] = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[eLeftArm]), 1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHand2Way2HandTouchTypeCS::Update()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i)
    {
        SR14ImpulseToHand2Way2HandTouchTypeCI &ci = components.entries[i];
        const SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties &cd = (*datatable)[ci.dataidx];
        CR14TouchInteractCS::MT *tics = ci.touchinteract.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle ticomp = ci.touchinteract.Component();
        if (!tics->Held(ticomp) || !tics->GrabbedByArm(ticomp, eLeftArm) || !tics->GrabbedByArm(ticomp, eRightArm))
            continue;
        CQuaternion targetori;
        for (unsigned __int64 armi = 0; armi < 2; ++armi)
        {
            EArm arm = (EArm)armi;
            if (tics->AttachedThisFrame(ticomp))
                ci.firstattachdeltatransf[arm] = tics->AttachObjectToHandTransform(ticomp, arm);
        }
        {
            CTransfQ handtransleft = tics->HandWorldTransform(ticomp, eLeftArm);
            CTransfQ handtransright = tics->HandWorldTransform(ticomp, eRightArm);
            C3Vector desiredaxis = (handtransright.T() - handtransleft.T()).Normalized();
            CTransfQ projectleft = CTransfQ::Combine(ci.firstattachdeltatransf[eLeftArm], handtransleft);
            CTransfQ projectright = CTransfQ::Combine(ci.firstattachdeltatransf[eRightArm], handtransright);
            C3Vector projectleftrightpos = CTransfQ::Combine(ci.firstattachdeltatransf[eRightArm].Inverse(), projectleft).T();
            C3Vector projectrightleftpos = CTransfQ::Combine(ci.firstattachdeltatransf[eLeftArm].Inverse(), projectright).T();
            C3Vector leftprojectaxis = (projectleftrightpos - handtransleft.T()).Normalized();
            C3Vector rightprojectaxis = (handtransright.T() - projectrightleftpos).Normalized();
            CQuaternion rotateleftprojectiontoaxis(leftprojectaxis, desiredaxis);
            CQuaternion rotaterightprojectiontoaxis(rightprojectaxis, desiredaxis);
            CQuaternion rotatedprojectleftori = rotateleftprojectiontoaxis * projectleft.R();
            CQuaternion rotatedprojectrightori = rotaterightprojectiontoaxis * projectright.R();
            targetori = CQuaternion::Slerp(0.5f, rotatedprojectleftori, rotatedprojectrightori);
        }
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
        float idt = GlobalClock()->InverseDelta();
        {
            CQuaternion tgtori = CQuaternion::Slerp(pct, curworld.R(), targetori);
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
