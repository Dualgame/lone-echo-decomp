#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "components/ctransformcs.h"
#include "components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphjoint.h"

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14RigidAttachConstraintCS::LocalTransform(SCompactPoolHandle comp) {
    SR14RigidAttachConstraintCI &ci = components.Get(comp);
    return SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, nullptr);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::AttachToParent(SCompactPoolHandle comp, CComponentHandle<CTransformCS> parenttrans, CComponentHandle<CPhysicsCS> firstphysicsancestor_)
{
    SR14RigidAttachConstraintCI &ci = components.Get(comp);
    ci.parenttransform = parenttrans;
    CComponentHandle<CPhysicsCS> &firstphysicsancestor = ci.parentphysics;
    if (firstphysicsancestor_.Valid())
        firstphysicsancestor = firstphysicsancestor_;
    else
        firstphysicsancestor = SR14ConstraintUtils::ParentPhysics(ci.parenttransform);

    if (firstphysicsancestor.Valid()) {
        const CPhTarget primbodytgt = ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.physics.Component());
        const CPhTarget ancestorprimbodytgt = firstphysicsancestor.ComponentSystem<CPhysicsCS>()->PrimaryBody_(firstphysicsancestor.Component());
        CPhBody *primbody = primbodytgt.ResolveBody();
        if (primbody) {
            CPhZone &zone = primbodytgt.ResolveBody()->ItemZone();
            if (ancestorprimbodytgt.HasTarget())
                zone.AddExclusionRecord(primbodytgt, ancestorprimbodytgt);
            else
                firstphysicsancestor.Invalidate();
        } else {
            RAD_ASSERT(false);
            return;
        }

        CPhBody *ancestorbody = ancestorprimbodytgt.ResolveBody();
        if (ancestorbody) {
            const CTransfQ ancestorbodyxform(ancestorbody->PosImmediate(), ancestorbody->OrientImmediate());
            const CTransfQ bodyxform(primbody->PosImmediate(), primbody->OrientImmediate());
            ci.deflocal = CTransfQ::CalcLocal(ancestorbodyxform, bodyxform);
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RigidAttachConstraintCS can't find primary body on '%s'", parenttrans.ComponentSystem<CTransformCS>()->ActorDisplayName(parenttrans.Component()));
            } while (0);
            return;
        }
    } else {
        ci.deflocal = SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, nullptr);
    }
    EnableComponent(comp, static_cast<EComponentEnableCategory>(0x80));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::DetachFromParent(SCompactPoolHandle hcomp)
{
    DisableComponent(hcomp, static_cast<EComponentEnableCategory>(0x80));
    SR14RigidAttachConstraintCI &ci = components.Get(hcomp);
    CComponentHandle<CPhysicsCS> &ancestorphysics = ci.parentphysics;
    if (ancestorphysics.Valid()) {
        const CPhTarget primbodytgt = ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.physics.Component());
        const CPhTarget ancestorprimbodytgt = ancestorphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ancestorphysics.Component());
        CPhBody *primbody = primbodytgt.ResolveBody();
        if (primbody) {
            CPhZone &zone = primbodytgt.ResolveBody()->ItemZone();
            if (ancestorprimbodytgt.HasTarget()) {
                RAD_ASSERT(zone.HasExclusionRecord(primbodytgt, ancestorprimbodytgt));
                zone.RemoveExclusionRecord(primbodytgt, ancestorprimbodytgt);
            }
        } else {
            RAD_ASSERT(false);
        }
    }
    ancestorphysics.Invalidate();
    ci.deflocal = CTransfQ(C3Vector(0.0f), CQuaternion());
    ci.parenttransform.Invalidate();
    ci.parentphysics.Invalidate();
    ci.physics.Find(gamespace, components.Owner(hcomp).actor, kEmptySymbol);
    ci.transform_.Find(ci.physics, kEmptySymbol);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::SetRigidLocalTransform(SCompactPoolHandle hcomp, CTransfQ transform)
{
    SR14RigidAttachConstraintCI &ci = components.Get(hcomp);
    CComponentHandle<CPhysicsCS> &ancestorphysics = ci.parentphysics;
    if (!ancestorphysics.Valid())
        return;
    CTransfQ ancestortrans(C3Vector(0.0f), CQuaternion());
    const CPhTarget ancestorprimbodytgt = ancestorphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ancestorphysics.Component());
    CPhBody *ancestorprimbody = ancestorprimbodytgt.ResolveBody();
    if (!ancestorprimbody)
        return;
    ancestortrans = CTransfQ(ancestorprimbody->PosImmediate(), ancestorprimbody->OrientImmediate());
    const CTransfQ parenttoworld = ci.parenttransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.parenttransform.Component());
    const CTransfQ world = CTransfQ::Combine(transform, parenttoworld);
    ci.deflocal = CTransfQ::CalcLocal(ancestortrans, world);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RigidAttachConstraintCS::InitRigidAttachConstraintCI(SR14RigidAttachConstraintCI &ci, const SR14RigidAttachConstraintCD::SProperties &data, SComponentID, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    const SActor actor(data.lookup.actorid);
    ci.dataidx = dataidx;
    ci.physics.Find(gamespace, actor, kEmptySymbol);
    RAD_ASSERT(ci.physics.Valid());
    ci.transform_.Find(gamespace, actor, kEmptySymbol);
    RAD_ASSERT(ci.transform_.Valid());
    if (data.flags.False(0x2u)) {
        CComponentHandle<CTransformCS> parent = ci.transform_.ComponentSystem<CTransformCS>()->Parent(ci.transform_.Component());
        CComponentHandle<CPhysicsCS> ancestor;
        AttachToParent(hcomp, parent, ancestor);
    } else {
        components.Disable(hcomp, 0x80);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::ReinitializeToPhysics(SCompactPoolHandle comp, CComponentHandle<CPhysicsCS> physics)
{
    SR14RigidAttachConstraintCI& ci = components.Get(comp);
    ci.physics = physics;
    ci.transform_.Find(physics, kEmptySymbol);
    components.Disable(comp, 0x80);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::RegisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid == ~0ull)
        constraintid = solver.RegisterConstraint(this, &CR14RigidAttachConstraintCS::Constraint);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14RigidAttachConstraintCS::UnregisterConstraint() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid != ~0ull) {
        solver.UnregisterConstraint(constraintid);
        constraintid = ~0ull;
    }
}
}}

namespace NRadEngine {
NRadGame::CR14RigidAttachConstraintCS::CR14RigidAttachConstraintCS(const CComponentSystemInit &init)
    : CComponentSystem(init), constraintid(~0ULL), datatable(nullptr) {}
}

namespace NRadEngine { namespace NRadGame {
CR14RigidAttachConstraintCS::~CR14RigidAttachConstraintCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14RigidAttachConstraintCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14RigidAttachConstraintCS::InitRigidAttachConstraintCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14RigidAttachConstraintCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::Constraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt)
{
    CR14RigidAttachConstraintCS *cs = static_cast<CR14RigidAttachConstraintCS *>(ctxt.context);
    SR14RigidAttachConstraintCI &ci = cs->components.Get(ctxt.handle);
    const SR14RigidAttachConstraintCD::SProperties &prop = (*cs->datatable)[ci.dataidx];
    const CComponentHandle<CPhysicsCS> &ancestorphysics = ci.parentphysics;
    SR14RigidAttachConstraintCI::SConstraintData &data = ci.constraintdata;

    const unsigned int doinit = ctxt.prepass && ctxt.iter == 0;
    if (doinit) {
        data.bodyid = SR14ConstraintUtils::BodyId(ci.physics);
        data.parentbodyid = SR14ConstraintUtils::BodyId(ancestorphysics);
    } else if (data.skip)
        return;

    SR14ConstraintUtils::CBodyLock body(ctxt.solver, data.bodyid);
    SR14ConstraintUtils::CBodyLock parentbody(ctxt.solver, data.parentbodyid);
    if (doinit) {
        data.skip = !SR14ConstraintUtils::SetupParentChildConstraint(ctxt.solver, body, parentbody, data.ccanmove, data.pcanmove, 0);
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
    if (ctxt.shock)
        SR14ConstraintUtils::ShockPropagation(body, parentbody, state.c.canmove, state.p.canmove);

    body.GoToDynamicFromFixed();
    parentbody.GoToDynamicFromFixed();
    state.p.world = SR14ConstraintUtils::ParentFrame(parentbody, ci.transform_, ci.parenttransform, nullptr);
    state.c.world = body.Frame(0);
    PH_VALIDATE(state.p.world.T());
    PH_VALIDATE(state.c.world.T());

    if (state.c.canmove || state.p.canmove) {
        CTransfQ local = ci.deflocal;
        unsigned int flipped = 0;
        if (state.p.canmove && !state.c.canmove) {
            CPhJoint::SResolutionJoint tmp = state.p;
            state.p = state.c;
            state.c = tmp;
            local.Invert();
            flipped = 1;
        }
        state.localtranslate = local.T();
        state.localorient = state.p.world.R().Conjugate() * state.c.world.R();
        SR14ConstraintUtils::SetupResolutionJoint(state.p, flipped ? body : parentbody);
        SR14ConstraintUtils::SetupResolutionJoint(state.c, flipped ? parentbody : body);
        state.ConstrainTranslation();
        state.ConstrainOrientationAtJoint(local.R(), 1);
        if (flipped) {
            CPhJoint::SResolutionJoint tmp = state.p;
            state.p = state.c;
            state.c = tmp;
        }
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

namespace NRadEngine { extern const unsigned __int64 kConstraintAudit; }
namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14RigidAttachConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    RAD_ASSERT(constraintid != ~0ull);
    if (kConstraintAudit)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "CONSTRAINTAUDIT: %s registers RigidAttachConstraint", gamespace->ActorDisplayName(components.Owner(hcomp).actor)); } while (0);
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    solver.RegisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14RigidAttachConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    if (constraintid != ~0ull) {
        CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
        solver.UnregisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::OnEnabledBeforeComponents()
{
    RegisterConstraint();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14RigidAttachConstraintCS::OnDisabledAfterComponents() { UnregisterConstraint(); }
}}
