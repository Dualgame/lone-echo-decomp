#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "components/ccomponentsystem.h"
#include "components/cinputcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "essentials/csymbol64.h"
#include "numerics/cmath.h"
#include "components/cphysicscs.h"
#include "numerics/ctransf.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "nodes/ccameranode.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <math.h>
#include "game/cncagame.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/presence/cpresence.h"
#include <float.h>
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitOrientationConstraintCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitOrientationConstraintCI) == 8, "sizeof NRadEngine::NRadGame::SInitOrientationConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitOrientationConstraintCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitOrientationConstraintCI::tics");
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { extern const float kOCNoise1Freq; }
namespace NRadEngine { extern const float kOCNoise2Freq; }
namespace NRadEngine { extern const float kOCNoise3Freq; }
namespace NRadEngine { extern const float kOCVelocityScalar; }
namespace NRadEngine { extern const float kOCMinVelocity; }
namespace NRadEngine { extern const float kOCExtentVelocityScalar; }
namespace NRadEngine { extern const float kOCExtentMinVelocity; }
namespace NRadEngine { extern const float kOCExtentDuration; }
namespace NRadEngine { extern const unsigned __int64 kConstraintAudit; }
namespace NRadEngine { extern const unsigned __int64 kRotationConstraintAllInOneDebug; }
namespace NRadEngine { extern const unsigned __int64 kOrientationConstraintRenderDebug; }
namespace NRadEngine { static const CSymbol64 kCR14OrientationConstraintCSError = RAD_SYM("CR14OrientationConstraintError Error: "); }

namespace NRadEngine { namespace NRadGame {
int SR14OrientationConstraintCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(prelockpriority);
    s.Copy(lockedlocalori);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
static void ApplyFriction(const SR14OrientationConstraintJoint &joint, CQuaternion &lr, const CPhZone &zone)
{
    const float sfric = joint.staticfriction;
    const float dfric = joint.dynamicfriction;
    const float elapseds = zone.LastElapsedS();

    if (sfric != 0.0f || dfric != 0.0f) {
        float angle;
        C3Vector axis(0.0f);
        CQuaternion orient = joint.prevlr;
        CQuaternion delta = lr * orient.Conjugate();
        if (delta.w < 0.0f)
            delta = CQuaternion(-delta);
        delta.ToAngleAxis(angle, axis);
        RAD_ASSERT(angle >= 0.0f && angle <= 3.14159274f);

        const unsigned int staticfrictionapplies = joint.prevlocalangvel.SquaredMag() < 1.0f;
        const unsigned int breaksstaticfriction = CMath::Abs(angle) > sfric * zone.LastElapsedS();
        if (staticfrictionapplies && !breaksstaticfriction)
            lr = joint.prevlr;
        else if (!staticfrictionapplies && dfric > 0.0f && dfric <= 1.0f) {
            delta.FromAngleAxis(angle * (1.0f - dfric), axis);
            lr = delta * orient;
        }
    }

    if (joint.maxlocalangvel != 0.0f) {
        float angle;
        C3Vector axis(0.0f);
        CQuaternion orient = joint.prevlr;
        CQuaternion delta = lr * orient.Conjugate();
        if (delta.w < 0.0f)
            delta = CQuaternion(-delta);
        delta.ToAngleAxis(angle, axis);
        RAD_ASSERT(angle >= 0.0f && angle <= 3.14159274f);
        if (angle / elapseds > joint.maxlocalangvel)
            delta.FromAngleAxis(joint.maxlocalangvel * elapseds, axis);
        lr = delta * orient;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void ConstrainOrientation(const SR14OrientationConstraintJoint &joint, CQuaternion &lr, const CPhZone &zone)
{
    ApplyFriction(joint, lr, zone);

    const CQuaternion circles = joint.deflocal.R() * joint.circles;
    CQuaternion pegs = lr * joint.pegs;
    CQuaternion local = circles.Conjugate() * pegs;
    CPhJoint::ResolveAngles(local, joint.angles.x, joint.angles.y, joint.angles.z);
    pegs = circles * local;
    lr = pegs * joint.pegs.Conjugate();
}
}}

namespace NRadEngine {

template <>
CComponentHandle<CInputCS>::CComponentHandle()
    : game(nullptr), gamespace(CSymbol64(-1LL)), compsys(CSymbol64(-1LL)), actor(), comp(), compname(CSymbol64(-1LL)) {}

template <>
CComponentHandle<NRadGame::CR14RumbleCS>::CComponentHandle()
    : game(nullptr), gamespace(CSymbol64(-1LL)), compsys(CSymbol64(-1LL)), actor(), comp(), compname(CSymbol64(-1LL)) {}

}

namespace NRadEngine {
namespace NRadGame {

CR14OrientationConstraintCS::CR14OrientationConstraintCS(const CComponentSystemInit & init)
    : CComponentSystem(init),
      datatable(nullptr),
      components(),
      constraintid(~0ull),
      inputhandle(),
      rumble() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14OrientationConstraintCS::~CR14OrientationConstraintCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
static float AngleBetweenInRotationDirection(const C3Vector &l, const C3Vector &r, const C3Vector &planenormal)
{
    if ((l - r).SquaredMag() < 1.1920929e-07f)
        return 0.0f;
    float angle = C3Vector::AngleBetween(l, r);
    if (C3Vector::Dot(planenormal, C3Vector::Cross(l, r)) < 0.0f)
        angle = 6.28318548f - angle;
    return angle;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14OrientationConstraintCS::CurrentOutputAngle(const C3Vector &pegatminrotation, const CQuaternion &invinitialrot, const CQuaternion &orientation, const C3Vector &initialpeg, const C3Vector &axis)
{
    const CQuaternion deltarot = invinitialrot * orientation;
    const C3Vector currentpeg = initialpeg * deltarot;
    const float currentangle = AngleBetweenInRotationDirection(pegatminrotation, currentpeg, axis);
    return currentangle;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::Constraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt)
{
    CR14OrientationConstraintCS *cs = static_cast<CR14OrientationConstraintCS *>(ctxt.context);
    SR14OrientationConstraintCI &ci = cs->components.Get(ctxt.handle);
    SR14OrientationConstraintJoint &joint = ci.joint;
    SR14OrientationConstraintCI::SConstraintData &data = ci.constraintdata;

    const unsigned int doinit = ctxt.prepass && ctxt.iter == 0;
    if (doinit) {
        data.bodyid = SR14ConstraintUtils::BodyId(ci.physics);
        data.parentbodyid = SR14ConstraintUtils::BodyId(ci.parentphysics);
    } else if (data.skip)
        return;

    SR14ConstraintUtils::CBodyLock body(ctxt.solver, data.bodyid);
    SR14ConstraintUtils::CBodyLock parentbody(ctxt.solver, data.parentbodyid);
    if (doinit) {
        data.skip = !SR14ConstraintUtils::SetupParentChildConstraint(ctxt.solver, body, parentbody, data.ccanmove, data.pcanmove, 0);
        if (data.skip)
            return;
    }

    CPhJoint::SResolutionState state;
    state.c.canmove = data.ccanmove;
    state.p.canmove = data.pcanmove;
    if (ctxt.shock)
        SR14ConstraintUtils::ShockPropagation(body, parentbody, state.c.canmove, state.p.canmove);

    body.GoToDynamicFromFixed();
    parentbody.GoToDynamicFromFixed();
    state.p.world = SR14ConstraintUtils::ParentFrame(parentbody, ci.transform_, ci.parenttransform, ci.parentnode);
    state.c.world = body.Frame(0);
    PH_VALIDATE(state.p.world.T());
    PH_VALIDATE(state.c.world.T());

    if (state.c.canmove || state.p.canmove) {
        const CQuaternion curori = state.p.world.R().Conjugate() * state.c.world.R();
        state.localtranslate = joint.deflocal.T();
        state.localorient = curori;
        SR14ConstraintUtils::SetupResolutionJoint(state.p, parentbody);
        SR14ConstraintUtils::SetupResolutionJoint(state.c, body);
        if (kRotationConstraintAllInOneDebug)
            state.ConstrainTranslation();

        CQuaternion newori = state.localorient;
        ConstrainOrientation(joint, newori, ctxt.solver->Zone());
        const unsigned int locked = ci.prelockpriority != -1.0f;
        if (locked)
            newori = ci.lockedlocalori;
        state.ConstrainOrientationAtJoint(newori, joint.angles.x < 1.1920929e-07f || joint.angles.y < 1.1920929e-07f || joint.angles.z < 1.1920929e-07f);
    }
    PH_VALIDATE(state.p.world.T());
    PH_VALIDATE(state.c.world.T());

    if (state.c.canmove)
        body.Project(state.c.world);
    if (state.p.canmove)
        parentbody.Project(state.p.world);
    body.GoToFixedFromDynamic();
    parentbody.GoToFixedFromDynamic();
}
}}

namespace NRadEngine { namespace NRadGame {
CQuaternion CR14OrientationConstraintCS::LocalOriFromPct(SR14OrientationConstraintCI &comp, float pct)
{
    const SR14OrientationConstraintCD::SProperties data = (*datatable)[comp.dataidx];
    if (data.MultiAxis())
        return CQuaternion();
    float deltafrominitial = comp.halfrange * 2.0f * pct - data.counterclockwiseangle * 0.0174532924f;
    CQuaternion tostartpos = CQuaternion::QFromAngleAxis(deltafrominitial, comp.axis);
    CQuaternion newrotation = comp.initialorientparentspace * tostartpos;
    return newrotation;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::RotateToOutputInternal(SR14OrientationConstraintCI &comp, float output, unsigned int warp)
{
    const SR14OrientationConstraintCD::SProperties data = (*datatable)[comp.dataidx];
    if (data.MultiAxis()) {
        RAD_ASSERT(0 && "RotateToOutputInternal not supported on multi axis orientation constraints!");
        return;
    }

    CQuaternion newrotation = LocalOriFromPct(comp, output);
    CTransfQ localtoparent = SR14ConstraintUtils::ParentChildConstraintCalcLocal(comp.parenttransform, comp.transform_, comp.parentnode);
    {
        float angle;
        C3Vector axis(0.0f);
        CQuaternion delta = localtoparent.R() * newrotation.Inverse();
        delta.ToAngleAxis(angle, axis);
        if (CMath::Abs(angle) < 1.1920929e-07f)
            return;
    }

    if (warp)
        comp.physics.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(comp.physics.Component(), 1);

    CTransfQ localtoworld;
    {
        localtoparent.SetR(newrotation);
        CTransfQ parenttoworld = SR14ConstraintUtils::ParentChildConstraintParentToWorld(comp.parenttransform, comp.transform_, comp.parentnode);
        localtoworld = CTransfQ::Combine(localtoparent, parenttoworld);
    }

    CTransformCS::MT *transformcs = comp.transform_.ComponentSystem<CTransformCS>();
    const SCompactPoolHandle transformhcomp = comp.transform_.Component();
    CTransfQ worldtoparent = transformcs->ComputeWorldToParentTransfQ(transformhcomp);
    CTransfQ newlocaltoparent = CTransfQ::Combine(localtoworld, worldtoparent);
    transformcs->DeferredSetLocalRotation(transformhcomp, newlocaltoparent.R());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::RotateToOutput(SCompactPoolHandle hcomp, float output, unsigned int warp)
{
    SR14OrientationConstraintCI &comp = components.Get(hcomp);
    RotateToOutputInternal(comp, output, warp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::LockToOri(SCompactPoolHandle hcomp, float t)
{
    RotateToOutput(hcomp, t, 0);
    SR14OrientationConstraintCI &ci = components.Get(hcomp);
    CQuaternion newlocalori = LocalOriFromPct(ci, t);
    if (!Locked(hcomp))
        SetLocked(hcomp, 1);
    ci.lockedlocalori = newlocalori;
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14OrientationConstraintCS::SetLocked(SCompactPoolHandle component, unsigned int locked)
{
    if (Locked(component) == locked)
        return;

    SR14OrientationConstraintCI &ci = components.Get(component);
    SR14OrientationConstraintCD::SProperties &cd = (*datatable)[ci.dataidx];
    CPhysicsCS::MT *pcs = ci.physics.ComponentSystem<CPhysicsCS>();

    if (locked) {
        ci.prelockpriority = pcs->Priority(ci.physics.Component());

        float parentpriority = INFINITY;
        if (ci.parentphysics.Valid())
            parentpriority = ci.parentphysics.ComponentSystem<CPhysicsCS>()->Priority(ci.parentphysics.Component());

        if (cd.flags.True(0x10) && parentpriority >= 100.0f)
            pcs->DeferredSetPriority(ci.physics.Component(), CMath::Max(100.0f, ci.prelockpriority));

        CTransfQ localtoparent = SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, ci.parentnode);
        ci.lockedlocalori = localtoparent.R();
    } else {
        pcs->DeferredSetPriority(ci.physics.Component(), ci.prelockpriority);
        ci.prelockpriority = -1.0f;
    }
}

}
}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::InitR14OrientationConstraintCI(SR14OrientationConstraintCI &comp, const SR14OrientationConstraintCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    const SActor actor(data.lookup.actorid);
    comp.dataidx = dataidx;
    comp.physics.Find(gamespace, actor, kEmptySymbol);
    if (!comp.physics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientationconstraintcs.cpp", 0x1d6, kCR14OrientationConstraintCSError, "Orientation constraint placed on actor with no physics component. Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());

    CPhysicsCS *phycs = comp.physics.ComponentSystem<CPhysicsCS>()->GetST();
    CPhBody *body = phycs->PrimaryBody(comp.physics.Component()).ResolveBody();
    if (!body)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientationconstraintcs.cpp", 0x1de, kCR14OrientationConstraintCSError, "Orientation constraint with no physics body. Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());

    comp.transform_.Find(gamespace, actor, kEmptySymbol);
    RAD_ASSERT(comp.transform_.Valid());
    CTransformCS::MT *transformcs = comp.transform_.ComponentSystem<CTransformCS>();
    const SCompactPoolHandle transformhandle = comp.transform_.Component();
    comp.parenttransform = transformcs->Parent(transformhandle);
    comp.parentnode = prcast_<CNode3D>(comp.transform_.ComponentSystem<CTransformCS>()->Node(comp.transform_.Component())->Parent());
    comp.parentphysics = SR14ConstraintUtils::ParentPhysics(comp.parenttransform);
    if (comp.parentphysics.Valid()) {
        CPhTarget primbodytgt = comp.parentphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(comp.parentphysics.Component());
        if (!primbodytgt.HasTarget())
            comp.parentphysics.Invalidate();
    }

    const SInitOrientationConstraintCI &init = *static_cast<const SInitOrientationConstraintCI *>(context);
    if (init.tics)
        comp.touch = init.tics->Component(compid.actor, kEmptySymbol);
    comp.washeld = 0;
    comp.prevoutput = -FLT_MAX;
    comp.axis = C3Vector::zero;
    comp.axis[data.rotationaxis] = 1.0f;
    const unsigned __int64 constrainedaxis = (data.rotationaxis + 1) % 3;

    SR14OrientationConstraintJoint &joint = comp.joint;
    joint.deflocal = transformcs->LocalTransform(transformhandle);
    joint.prevlr = joint.deflocal.R();
    joint.prevlocalangvel = phycs->LocalAngularVelocity(comp.physics.Component());
    if (joint.deflocal.R().w < 0.0f) {
        joint.deflocal.R() = CQuaternion(-joint.deflocal.R());
    }
    joint.angles.x = joint.angles.y = joint.angles.z = 3.14159274f;
    joint.circles.Identity();
    if (data.MultiAxis()) {
        joint.angles[0] = data.xdof * 0.0174532924f * 0.5f;
        joint.angles[1] = data.ydof * 0.0174532924f * 0.5f;
        joint.angles[2] = data.zdof * 0.0174532924f * 0.5f;
    } else {
        joint.angles[data.rotationaxis] = 0.0f;
        const float totalangle = data.counterclockwiseangle + data.clockwiseangle;
        joint.angles[constrainedaxis] = totalangle * 0.0174532924f * 0.5f;
        const float halfrange = totalangle * 0.5f;
        const float offsetpegangle = (data.counterclockwiseangle - halfrange) * 0.0174532924f;
        joint.pegs = CQuaternion::QFromAngleAxis(offsetpegangle, comp.axis);
    }
    joint.staticfriction = 0.0174532924f * data.staticfrictiondeg;
    joint.dynamicfriction = data.dynamicfrictiondeg;
    joint.maxlocalangvel = 0.0174532924f * data.maxlocalangveldeg;

    const C3Vector &angles = comp.joint.angles;
    const CQuaternion &pegs = comp.joint.pegs;
    {
        C3Vector constrainedpeg = C3Vector::zero;
        constrainedpeg[constrainedaxis] = 1.0f;
        comp.halfrange = angles[constrainedaxis];
        comp.initialpeg = constrainedpeg * pegs;
        CQuaternion halfrangerot;
        halfrangerot.FromAngleAxis(-comp.halfrange, comp.axis);
        comp.pegatminrotation = constrainedpeg * halfrangerot;

        CQuaternion orient = transformcs->LocalRotation(transformhandle);
        comp.invinitialrot = orient.Inverse();
    }

    if (!data.MultiAxis()) {
        unsigned int outputaxiscontrained, pegrotationok;
        pegrotationok = outputaxiscontrained = 1;
        pegrotationok = comp.initialpeg[data.rotationaxis] == 0.0f;
        outputaxiscontrained = angles[data.rotationaxis] == 0.0f;
        if (!pegrotationok)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientationconstraintcs.cpp", 0x248, kCR14OrientationConstraintCSError, "Ori constraint pegs moved around some axis other than output axis. This is currently not supported. Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());
        if (!outputaxiscontrained)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientationconstraintcs.cpp", 0x24e, kCR14OrientationConstraintCSError, "Peg in the output rotation axis must be fully constrained (i.e. set to 0 degrees of free rotation). Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());
    }

    comp.interactoutput.Find(gamespace, actor, data.lookup.name);
    if (!comp.interactoutput.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientationconstraintcs.cpp", 0x255, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on %s required by R14OrientationConstraint", gamespace->ActorDisplayName(data.lookup.actorid));

    comp.prelockpriority = -1.0f;
    comp.initialorientparentspace = transformcs->LocalRotation(transformhandle);
    if (data.MultiAxis()) {
        if (data.starttrans != CTransfQ::identity) {
            transformcs->GetST()->SetLocalTransform(transformhandle, data.starttrans);
            phycs->SetForceWarp(comp.physics.Component(), 1);
        }
    } else {
        RotateToOutput(hcomp, data.startposition, 1);
        comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(comp.interactoutput.Component(), data.startposition);
    }
    SetLocked(hcomp, data.StartLocked());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::Reinitialize(SCompactPoolHandle hcomp, CComponentHandle<CPhysicsCS> &newphysics, CComponentHandle<CPhysicsCS> &newparentphysics, CQuaternion newworldlockedori)
{
    SR14OrientationConstraintCI &ci = components.Get(hcomp);
    SR14OrientationConstraintJoint &joint = ci.joint;
    ci.physics = newphysics;
    ci.transform_.Find(newphysics, kEmptySymbol);
    ci.parentphysics = newparentphysics;
    ci.parentnode = nullptr;
    if (ci.parentphysics.Valid()) {
        ci.parenttransform.Find(newparentphysics, kEmptySymbol);
        ci.lockedlocalori = ci.parenttransform.ComponentSystem<CTransformCS>()->ComputeWorldToLocalTransfQ(ci.parenttransform.Component()).R() * newworldlockedori;
        SetLocked(hcomp, 1);
        joint.deflocal = SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, nullptr);
    } else {
        ci.parenttransform.Invalidate();
        ci.lockedlocalori = newworldlockedori;
        SetLocked(hcomp, 1);
        joint.deflocal = ci.transform_.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.transform_.Component());
    }
    joint.angles = C3Vector(6.28318548f, 6.28318548f, 6.28318548f);
    joint.staticfriction = 0.0f;
    joint.dynamicfriction = 0.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::UpdateBeforePhysics()
{
    if (!CGlobal<CR14Game>(nullptr)->UseTouchControls()) {
        CInputCS::MT *inputcs = inputhandle.ComponentSystem<CInputCS>();
        const unsigned int activatepressed = inputcs->Pressed(inputhandle.Component(), (unsigned __int64)this, gamepadactivateinput, nullptr);
        if (activatepressed) {
            for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
                SR14OrientationConstraintCI &comp = components.entries[i];
                C3Vector playerpos(0.0f);
                C3Vector playerlook(0.0f);
                CComponentHandle<CR14PlayerNavCS> holder;
                holder.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
                SR14TouchInteractUtils::PlayerPosLookDirLevelSpace(holder, gamespace, playerpos, playerlook);
                const unsigned int looking = SR14TouchInteractUtils::IsPlayerLookingAtTransform(comp.transform_, playerpos, playerlook);
                if (looking) {
                    const float output = comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->OutputValue(comp.interactoutput.Component());
                    if (output < 0.5f)
                        RotateToOutputInternal(comp, 1.0f, 0);
                    else
                        RotateToOutputInternal(comp, 0.0f, 0);
                }
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::UpdateAfterPhysics()
{
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14OrientationConstraintCI &comp = components.entries[i];
        const SR14OrientationConstraintCD::SProperties &data = (*datatable)[comp.dataidx];

        CTransfQ localtoparent = SR14ConstraintUtils::ParentChildConstraintCalcLocal(comp.parenttransform, comp.transform_, comp.parentnode);
        const CQuaternion orientation = localtoparent.R();
        comp.joint.prevlr = orientation;
        comp.joint.prevlocalangvel = comp.physics.ComponentSystem<CPhysicsCS>()->LocalAngularVelocity(comp.physics.Component());
        if (data.flags.True(0x4))
            continue;
        if (data.flags.True(0x8))
            continue;

        const float angle = CurrentOutputAngle(comp.pegatminrotation, comp.invinitialrot, orientation, comp.initialpeg, comp.axis);
        const float fullrange = comp.halfrange * 2.0f;
        float pct = angle / fullrange;
        if (pct > 1.0f) {
            const float unusedrange = 6.28318548f - fullrange;
            const float wrapthreshold = fullrange + unusedrange / 2.0f;
            if (angle < wrapthreshold)
                pct = 1.0f;
            else
                pct = 0.0f;
        }
        const float progress = CMath::Clamp<float>(pct, 0.0f, 1.0f);
        comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(comp.interactoutput.Component(), progress);

        const unsigned int touchvalid = tics && tics->IsComponentValid(comp.touch);
        const unsigned int held = touchvalid && tics->Held(comp.touch);
        const CPhBody *body = nullptr;
        if (held)
            body = tics->PhBody(comp.touch);
        else {
            CPhTarget bodytgt = comp.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody(comp.physics.Component());
            body = bodytgt.ResolveBody();
        }
        const float vel = body ? body->AngularVelocity().Mag() : 0.0f;

        if (comp.prevoutput < 0.0f)
            comp.prevoutput = progress;
        const float prevangle = comp.prevoutput * comp.halfrange * 2.0f;
        const unsigned int minlimit = comp.prevoutput > 0.01f && progress <= 0.01f;
        const unsigned int maxlimit = comp.prevoutput < 0.99f && progress >= 0.99f;
        comp.prevoutput = progress;

        if (touchvalid) {
            if (held) {
                const unsigned int leftarm = tics->GrabbedByArm(comp.touch, eLeftArm);
                if (!comp.washeld) {
                    comp.washeld = 1;
                    SR14RumbleData sdata;
                    comp.shakeid = rcs->DeferredShake(rumble.Component(), sdata);
                }
                if (comp.shakeid.Ready()) {
                    comp.rumblesamples.RemoveAll();
                    const float movement = CMath::Abs(angle - prevangle);
                    const float speedscale = CMath::Max(vel, kOCMinVelocity);
                    const float amplitude = (minlimit || maxlimit) ? 0.0f : CMath::Saturate(speedscale * kOCVelocityScalar);
                    CR14RumbleCS::Noise(movement, amplitude, kOCNoise1Freq, kOCNoise2Freq, kOCNoise3Freq, comp.rumblesamples);
                    rcs->DeferredUpdateShake(rumble.Component(), comp.shakeid.Get(), leftarm ? &comp.rumblesamples : nullptr, leftarm ? nullptr : &comp.rumblesamples);
                }
                if (minlimit || maxlimit) {
                    SR14RumbleData sdata;
                    sdata.seconds = kOCExtentDuration;
                    sdata.priority = 10;
                    const float amplitude = CMath::Saturate(CMath::Max(vel, kOCExtentMinVelocity) * kOCExtentVelocityScalar);
                    if (leftarm) {
                        sdata.lefttouchmotor.amplitude = amplitude;
                        sdata.lefttouchmotor.application = 4;
                    } else {
                        sdata.righttouchmotor.amplitude = amplitude;
                        sdata.righttouchmotor.application = 4;
                    }
                    rcs->DeferredShake(rumble.Component(), sdata);
                }
            } else if (comp.washeld && comp.shakeid.Ready()) {
                comp.washeld = 0;
                rcs->DeferredRemoveShake(rumble.Component(), comp.shakeid.Get());
                comp.shakeid.Reset();
            }
        }

        if (kOrientationConstraintRenderDebug) {
            CTransformCS::MT *transformcs = comp.transform_.ComponentSystem<CTransformCS>();
            const C3Vector pos = transformcs->ComputeLocalToWorldTransfQ(comp.transform_.Component()).T();
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::RegisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid == ~0ull)
        constraintid = solver.RegisterConstraint(this, &CR14OrientationConstraintCS::Constraint);
}
void CR14OrientationConstraintCS::UnregisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid != ~0ull) {
        solver.UnregisterConstraint(constraintid);
        constraintid = ~0ull;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    if (!datatable)
        return 0;
    components.Initialize(datatable->Used(), *mspace);
    SInitOrientationConstraintCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14OrientationConstraintCS::InitR14OrientationConstraintCI, &init));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    rumble.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    gamepadactivateinput = SR14TouchInteractUtils::BindSinglePressInput(inputhandle, RAD_SYM("FaceButton3"), RAD_SYM("GamepadActivate"), (unsigned __int64)this);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::RemoveReferences()
{
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientationConstraintCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14OrientationConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    RAD_ASSERT(constraintid != ~0ull);
    if (kConstraintAudit)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "CONSTRAINTAUDIT: %s registers OrientationConstraint", gamespace->ActorDisplayName(components.Owner(hcomp).actor)); } while (0);
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    solver.RegisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14OrientationConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    if (constraintid != ~0ull) {
        CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
        solver.UnregisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
    }
    if (ci.shakeid.Ready()) {
        CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
        rcs->DeferredRemoveShake(rumble.Component(), ci.shakeid.Get());
        ci.shakeid.Reset();
        ci.washeld = 0;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::OnEnabledBeforeComponents()
{
    RegisterConstraint();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::OnDisabledAfterComponents()
{
    UnregisterConstraint();
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14OrientationConstraintCS::Angles(SCompactPoolHandle component) const {
    return components.Get(component).joint.angles;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::SetAngles(SCompactPoolHandle cmpt, C3Vector angles) {
    NRadGame::SR14OrientationConstraintCI &ci = components.Get(cmpt);
    ci.joint.angles = angles;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14OrientationConstraintCS::SetMaxLocalAngularVelocity(SCompactPoolHandle component, float maxangvel) {
    SR14OrientationConstraintCI &ci = components.Get(component);
    ci.joint.maxlocalangvel = 0.0174532924f * maxangvel;
}
}}
