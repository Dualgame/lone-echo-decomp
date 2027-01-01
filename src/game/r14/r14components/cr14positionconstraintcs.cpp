#include "game/r14/r14components/cr14positionconstraintcs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/numerics/cgeomath.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "engine/libs/physics/cphbody.h"
#include "game/cncagamespace.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { static const CSymbol64 kCR14PositionConstraintCSError = RAD_SYM("CR14PositionConstraintError Error: "); }
namespace NRadEngine { namespace NRadGame {
static void WorldConstraintTranslation(CPhJoint::SResolutionState &s)
{
    C3Vector act = s.c.world.T();
    C3Vector exp = s.p.world.T() + s.localtranslate;
    C3Vector delta = exp - act;
    if (s.p.canmove) {
        if (s.c.canmove) {
            const C3Vector imp = CGeoMath::ClosingImpulse(act, exp, s.c.com, s.p.com, s.c.imass, s.p.imass, s.c.iit, s.p.iit);
            s.c.ApplyImpulse(act, imp);
            s.p.ApplyImpulse(exp, -imp);
        } else {
            const C3Vector imp = CGeoMath::ClosingImpulse(exp, -delta, s.p.com, s.p.imass, s.p.iit);
            s.p.ApplyImpulse(exp, imp);
        }
    } else {
        RAD_ASSERT(s.c.canmove);
        const C3Vector imp = CGeoMath::ClosingImpulse(act, delta, s.c.com, s.c.imass, s.c.iit);
        s.c.ApplyImpulse(act, imp);
    }

    act = s.c.world.T();
    exp = s.p.world.T() + s.localtranslate;
    delta = exp - act;
    if (s.p.canmove) {
        if (s.c.canmove) {
            const float totmass = 1.0f / (s.p.imass + s.c.imass);
            s.c.Translate(delta * s.c.imass * totmass);
            s.p.Translate(-delta * s.p.imass * totmass);
        } else {
            s.p.Translate(-delta);
        }
    } else {
        RAD_ASSERT(s.c.canmove);
        s.c.Translate(delta);
    }
    s.localorient = s.p.world.R().Conjugate() * s.c.world.R();
}
}}

namespace NRadEngine { extern const unsigned __int64 kRotationConstraintAllInOneDebug; }
namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::Constraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt)
{
    if (kRotationConstraintAllInOneDebug)
        return;
    CR14PositionConstraintCS *cs = static_cast<CR14PositionConstraintCS *>(ctxt.context);
    SR14PositionConstraintCI &ci = cs->components.Get(ctxt.handle);
    const SR14PositionConstraintCD::SProperties &prop = (*cs->datatable)[ci.dataidx];
    SR14PositionConstraintCI::SConstraintData &data = ci.constraintdata;

    const unsigned int doinit = ctxt.prepass && ctxt.iter == 0;
    if (doinit) {
        data.bodyid = SR14ConstraintUtils::BodyId(CComponentHandle<CPhysicsCS>(ci.physics));
        data.parentbodyid = SR14ConstraintUtils::BodyId(ci.parentphysics);
    } else if (data.skip)
        return;

    SR14ConstraintUtils::CBodyLock body(ctxt.solver, data.bodyid);
    SR14ConstraintUtils::CBodyLock parentbody(ctxt.solver, data.parentbodyid);
    if (doinit) {
        unsigned int contested = 0;
        if (body.Valid() && parentbody.Valid()) {
            const C3Vector targetpos = parentbody.Frame(0).T() + ci.physicsconstraintdata.deflocal.T() * parentbody.Frame(0).R();
            contested = (body.Frame(0).T() - targetpos).SquaredMag() > 1.00000011e-06f;
        }
        data.skip = !SR14ConstraintUtils::SetupParentChildConstraint(ctxt.solver, body, parentbody, data.ccanmove, data.pcanmove, contested);
        if (prop.overridepriorityrelationship == 1) {
            data.pcanmove = 0;
            data.ccanmove = 1;
        } else if (prop.overridepriorityrelationship == 2) {
            data.pcanmove = 1;
            data.ccanmove = 0;
        } else if (prop.overridepriorityrelationship == 3) {
            data.pcanmove = 1;
            data.ccanmove = 1;
        }
        if (data.skip)
            return;
    }

    CPhJoint::SResolutionState state;
    state.c.canmove = data.ccanmove;
    state.p.canmove = data.pcanmove;
    if (ctxt.shock && prop.overridepriorityrelationship != 1 && prop.overridepriorityrelationship != 2)
        SR14ConstraintUtils::ShockPropagation(body, parentbody, state.c.canmove, state.p.canmove);

    body.GoToDynamicFromFixed();
    parentbody.GoToDynamicFromFixed();
    state.p.world = SR14ConstraintUtils::ParentFrame(parentbody, CComponentHandle<CTransformCS>(ci.transform_), ci.parenttransform, nullptr);
    state.c.world = body.Frame(0);
    PH_VALIDATE(state.p.world.T());
    PH_VALIDATE(state.c.world.T());

    if (state.c.canmove || state.p.canmove) {
        const SR14PositionConstraintJoint &joint = ci.physicsconstraintdata;
        state.localtranslate = joint.deflocal.T();
        state.localorient = state.p.world.R().Conjugate() * state.c.world.R();
        SR14ConstraintUtils::SetupResolutionJoint(state.p, parentbody);
        SR14ConstraintUtils::SetupResolutionJoint(state.c, body);
        if (prop.flags.False(0x2u))
            state.ConstrainTranslation();
        else
            WorldConstraintTranslation(state);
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
int CR14PositionConstraintCS::InitPositionConstraintCI(SR14PositionConstraintCI &ci, const SR14PositionConstraintCD::SProperties &data, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    const SActor actor(data.lookup.actorid);
    ci.dataidx = dataidx;
    ci.physics.Find(gamespace, actor, kEmptySymbol);
    if (!ci.physics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14positionconstraintcs.cpp", 217, kCR14PositionConstraintCSError, "Position constraint placed on actor with  no physics component. Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());
    CPhysicsCS *pcs = ci.physics.ComponentSystem<CPhysicsCS>()->GetST();
    if (!pcs->PrimaryBody(ci.physics.Component()).ResolveBody())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14positionconstraintcs.cpp", 225, kCR14PositionConstraintCSError, "Position constraint with no physics body Actor: %s, Component: %s", gamespace->ActorDisplayName(actor), data.lookup.name.String());

    ci.transform_.Find(gamespace, actor, kEmptySymbol);
    RAD_ASSERT(ci.transform_.Valid());
    CTransformCS::MT *tcs = ci.transform_.ComponentSystem<CTransformCS>();
    const SCompactPoolHandle hxf = ci.transform_.Component();
    ci.parenttransform = tcs->Parent(hxf);
    ci.parentphysics = SR14ConstraintUtils::ParentPhysics(ci.parenttransform);
    if (ci.parentphysics.Valid()) {
        const CPhTarget parentbody = ci.parentphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(ci.parentphysics.Component());
        if (!parentbody.HasTarget())
            ci.parentphysics.Invalidate();
    }
    SR14PositionConstraintJoint &joint = ci.physicsconstraintdata;
    joint.deflocal = CTransfQ(tcs->LocalTransform(hxf).T(), CQuaternion());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::RegisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid == ~0ull)
        constraintid = solver.RegisterConstraint(this, &CR14PositionConstraintCS::Constraint);
}
}}

namespace NRadEngine {
namespace NRadGame {

CR14PositionConstraintCS::CR14PositionConstraintCS(const CComponentSystemInit & init)
    : CComponentSystem(init),
      constraintid(~0ull),
      datatable(nullptr),
      components() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14PositionConstraintCS::~CR14PositionConstraintCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PositionConstraintCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14PositionConstraintCS::InitPositionConstraintCI, 0));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
int CR14PositionConstraintCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PositionConstraintCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { extern const unsigned __int64 kConstraintAudit; }
namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14PositionConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    RAD_ASSERT(constraintid != ~0ull);
    if (kConstraintAudit)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "CONSTRAINTAUDIT: %s registers PositionConstraint", gamespace->ActorDisplayName(components.Owner(hcomp).actor)); } while (0);
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    solver.RegisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14PositionConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    if (constraintid != ~0ull) {
        CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
        solver.UnregisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::OnEnabledBeforeComponents()
{
    RegisterConstraint();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14PositionConstraintCS::OnDisabledAfterComponents() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid != ~0ull) {
        solver.UnregisterConstraint(constraintid);
        constraintid = ~0ull;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector CR14PositionConstraintCS::ParentToChildOffset(SCompactPoolHandle hcomp) const {
    SR14PositionConstraintCI &comp = components.Get(hcomp);
    return comp.physicsconstraintdata.deflocal.T();
}
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PositionConstraintCS::CurrentParentToChildOffset(SCompactPoolHandle hcomp) const
{
    const SR14PositionConstraintCI &ci = components.Get(hcomp);
    C3Vector parentpos(0.0f);
    if (ci.parentphysics.Valid()) {
        const CPhTarget parenttgt = ci.parentphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(ci.parentphysics.Component());
        CPhBody *parentbody = parenttgt.ResolveBody();
        if (parentbody)
            parentpos = parentbody->PosImmediate();
    }
    C3Vector childpos(0.0f);
    if (ci.physics.Valid()) {
        const CPhTarget childtgt = ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody(ci.physics.Component());
        CPhBody *childbody = childtgt.ResolveBody();
        if (childbody)
            childpos = childbody->PosImmediate();
    }
    return childpos - parentpos;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::SetParent(SCompactPoolHandle hcomp, CComponentHandle<CPhysicsCS> parent)
{
    SR14PositionConstraintCI &ci = components.Get(hcomp);
    if (Enabled(hcomp)) {
        const SR14PositionConstraintCD::SProperties &data = (*datatable)[ci.dataidx];
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to set parent on R14PositionConstraint %s/%s while it was enabled. Please disable component before changing parent.", data.lookup.actornodeid.String(), data.lookup.name.String()); } while (0);
    } else {
        ci.parentphysics = parent;
        ci.parenttransform.Find(parent, kEmptySymbol);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PositionConstraintCS::CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14PositionConstraintCD>(*(CTableXT<SR14PositionConstraintCD::SProperties> *)data, actor, *datatable, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PositionConstraintCS::SetParentToChildOffset(SCompactPoolHandle handle, C3Vector offset) {
    NRadGame::SR14PositionConstraintCI &ci = components.Get(handle);
    ci.physicsconstraintdata.deflocal.SetT(offset);
}
}}
