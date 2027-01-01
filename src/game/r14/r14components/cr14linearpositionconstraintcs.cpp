#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "components/ccomponentsystem.h"
#include "components/cinputcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitLinearPositionConstraintCI {
public:
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitLinearPositionConstraintCI) == 8, "sizeof NRadEngine::NRadGame::SInitLinearPositionConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitLinearPositionConstraintCI, tics) == 0, "offsetof NRadEngine::NRadGame::SInitLinearPositionConstraintCI::tics");
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/nodes/cnode3d.h"

#include "engine/libs/components/ctransformcs.h"

#include "engine/libs/physics/cphjoint.h"

#include "engine/libs/physics/cphid.h"

#include "game/r14/r14utils/sr14constraintutils.h"

#include "game/r14/r14game/cr14gameplayconstraintsolver.h"

#include <float.h>

#include "engine/libs/error/cerrmsg.h"

#include "engine/libs/nodes/cphysicsnode.h"

#include "engine/libs/presence/cpresence.h"

#include "game/r14/r14components/cr14interactoutputcs.h"

#include "engine/libs/simulation/cclock.h"

#include "game/r14/r14utils/cr14utils.h"

#include "game/r14/r14utils/sr14touchinteractutils.h"

#include "game/r14/r14components/cr14playernavcs.h"

#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cquaternion.h"
namespace NRadEngine {
namespace NRadGame {
int SR14LinearPositionConstraintCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(lockedposition);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static C3Vector StartPosition(CncaGameSpace::MT *, const SR14LinearPositionConstraintCI &ci, const SR14LinearPositionConstraintCD::SProperties &cd)
{
    switch (cd.type) {
    case SR14LinearPositionConstraintCD::ePoints:
        if (ci.parenttransform.Valid()) {
            const CTransformCS::MT *parentxfcs = ci.parenttransform.ComponentSystem<CTransformCS>();
            return cd.startposition * parentxfcs->ComputeLevelToLocalTransfQ(ci.parenttransform.Component());
        } else {
            RAD_ASSERT(ci.parentnode != nullptr);
            const CTransfQ leveltoparent = CNode3D::ComputeLevelToLocalTransfQ(ci.parentnode);
            return cd.startposition * leveltoparent;
        }
    case SR14LinearPositionConstraintCD::eDynPosAndDelta:
        return ci.dynstartpos;
    case SR14LinearPositionConstraintCD::eTransforms:
        return ci.starttransform.ComponentSystem<CTransformCS>()->LocalPosition(ci.starttransform.Component());
    default:
        RAD_ASSERT(false && "Bad data for linear constraint");
        return C3Vector::realmax;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
static C3Vector EndPosition(CncaGameSpace::MT *, const SR14LinearPositionConstraintCI &ci, const SR14LinearPositionConstraintCD::SProperties &cd)
{
    switch (cd.type) {
    case SR14LinearPositionConstraintCD::ePoints:
        if (ci.parenttransform.Valid()) {
            const CTransformCS::MT *parentxfcs = ci.parenttransform.ComponentSystem<CTransformCS>();
            return cd.endposition * parentxfcs->ComputeLevelToLocalTransfQ(ci.parenttransform.Component());
        } else {
            RAD_ASSERT(ci.parentnode != nullptr);
            const CTransfQ leveltoparent = CNode3D::ComputeLevelToLocalTransfQ(ci.parentnode);
            return cd.endposition * leveltoparent;
        }
    case SR14LinearPositionConstraintCD::eTransforms:
        return ci.endtransform.ComponentSystem<CTransformCS>()->LocalPosition(ci.endtransform.Component());
    case SR14LinearPositionConstraintCD::eDynPosAndDelta:
        return ci.dynstartpos + ci.starttoend;
    default:
        RAD_ASSERT(false && "Bad data for linear constraint");
        return C3Vector::realmax;
    }
}

static float PctAlongAxis(C3Vector start, C3Vector axis, C3Vector pos, float axismag)
{
    const C3Vector tostart = pos - start;
    const float pctalongaxis = C3Vector::Dot(tostart, axis) / axismag;
    return pctalongaxis;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14LinearPositionConstraintCS::Constraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt)
{
    CR14LinearPositionConstraintCS *cs = static_cast<CR14LinearPositionConstraintCS *>(ctxt.context);
    SR14LinearPositionConstraintCI &ci = cs->components.Get(ctxt.handle);
    const SR14LinearPositionConstraintCD::SProperties cd = (*cs->datatable)[ci.dataidx];
    SR14LinearPositionConstraintCI::SConstraintData &data = ci.constraintdata;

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
        if (cd.overridepriorityrelationship == 1) {
            data.pcanmove = 0;
            data.ccanmove = 1;
        } else if (cd.overridepriorityrelationship == 2) {
            data.pcanmove = 1;
            data.ccanmove = 0;
        } else if (cd.overridepriorityrelationship == 3) {
            data.pcanmove = 1;
            data.ccanmove = 1;
        }
        data.startpos = StartPosition(cs->GameSpaceMT(), ci, cd);
        data.endpos = EndPosition(cs->GameSpaceMT(), ci, cd);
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

    C3Vector closestposonaxisparentspace(0.0f);
    {
        const C3Vector axis = data.endpos - data.startpos;
        const float axismag = axis.Mag();
        const C3Vector axisdir = (1.0f / axismag) * axis;
        const C3Vector childpos = SR14ConstraintUtils::ToParentFrame(state.c.world, state.p.world).T();
        float targetpctalongaxisline = PctAlongAxis(data.startpos, axisdir, childpos, axismag);
        const C3Vector posonaxis = data.startpos + axisdir * targetpctalongaxisline;
        const C3Vector offaxis = childpos - posonaxis;
        if (offaxis.SquaredMag() < 9.09494702e-13f)
            return;
        if (ci.lockedposition != FLT_MAX)
            targetpctalongaxisline = ci.lockedposition;
        const float pct = CMath::Clamp<float>(targetpctalongaxisline, 0.0f, 1.0f);
        closestposonaxisparentspace = data.startpos + pct * axis;
    }
    PH_VALIDATE(state.p.world.T());
    PH_VALIDATE(state.c.world.T());

    if (state.c.canmove || state.p.canmove) {
        state.localtranslate = closestposonaxisparentspace;
        SR14ConstraintUtils::SetupResolutionJoint(state.p, parentbody);
        SR14ConstraintUtils::SetupResolutionJoint(state.c, body);
        state.ConstrainTranslation();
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
}
}

namespace NRadEngine { namespace NRadGame {
void CR14LinearPositionConstraintCS::RegisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid == ~0ull)
        constraintid = solver.RegisterConstraint(this, &CR14LinearPositionConstraintCS::Constraint);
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

namespace NRadEngine { namespace NRadGame {

CR14LinearPositionConstraintCS::CR14LinearPositionConstraintCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(nullptr),
      components(),
      inputhandle(),
      rumble(),
      constraintid(~0ull) {}

}}

namespace NRadEngine { namespace NRadGame {
CR14LinearPositionConstraintCS::~CR14LinearPositionConstraintCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14LinearPositionConstraintCS::InitR14LinearPositionConstraintCI(SR14LinearPositionConstraintCI &comp, const SR14LinearPositionConstraintCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    const SActor actor(data.lookup.actorid);
    comp.dataidx = dataidx;
    comp.physics.Find(gamespace, actor, kEmptySymbol);
    comp.transform_.Find(gamespace, actor, kEmptySymbol);
    const SInitLinearPositionConstraintCI &init = *static_cast<const SInitLinearPositionConstraintCI *>(context);
    if (init.tics)
        comp.touch = init.tics->Component(compid.actor, kEmptySymbol);
    comp.washeld = 0;
    if (!comp.physics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x156, RAD_SYM("RAD:DATA ERROR"), "%s comp on actor %s failed to find comp %s on actor %s", compid.componentname.String(), gamespace->ActorDisplayName(compid.actor), data.lookup.actornodeid.String(), kEmptySymbol.String());
    if (!comp.transform_.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x158, RAD_SYM("RAD:DATA ERROR"), "%s comp on actor %s failed to find comp %s on actor %s", compid.componentname.String(), gamespace->ActorDisplayName(compid.actor), data.lookup.actornodeid.String(), kEmptySymbol.String());

    comp.parenttransform = comp.transform_.ComponentSystem<CTransformCS>()->Parent(comp.transform_.Component());
    comp.parentnode = prcast_<CNode3D>(comp.transform_.ComponentSystem<CTransformCS>()->Node(comp.transform_.Component())->Parent());
    comp.parentphysics = SR14ConstraintUtils::ParentPhysics(comp.parenttransform);
    if (comp.parentphysics.Valid()) {
        CPhTarget primbodytgt = comp.parentphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(comp.parentphysics.Component());
        if (!primbodytgt.HasTarget())
            comp.parentphysics.Invalidate();
    }

    comp.interactoutput.Find(gamespace, actor, data.lookup.name);
    if (!comp.interactoutput.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x16a, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on %s required by R14LinearPositionConstraintTouchInteract", gamespace->ActorDisplayName(data.lookup.actorid));

    if (data.type == SR14LinearPositionConstraintCD::eTransforms) {
        comp.starttransform.Find(gamespace, data.starttransform.actor.NodeID(), data.starttransform.component);
        if (!comp.starttransform.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x173, RAD_SYM("RAD:DATA ERROR"), "Could not find start transform %s on actor %s required by R14LinearPositionConstraintTouchInteract", data.starttransform.component.String(), gamespace->ActorDisplayName(data.lookup.actorid));
        comp.endtransform.Find(gamespace, data.endtransform.actor.NodeID(), data.endtransform.component);
        if (!comp.endtransform.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x17b, RAD_SYM("RAD:DATA ERROR"), "Could not find end transform %s on actor %s required by R14LinearPositionConstraintTouchInteract", data.endtransform.component.String(), gamespace->ActorDisplayName(data.lookup.actorid));

        CPhysicsNode *node = comp.transform_.ComponentSystem<CTransformCS>()->GetST()->Node(comp.transform_.Component());
        CPhysicsNode *starttransnode = comp.starttransform.ComponentSystem<CTransformCS>()->GetST()->Node(comp.starttransform.Component());
        CPhysicsNode *endtransnode = comp.endtransform.ComponentSystem<CTransformCS>()->GetST()->Node(comp.starttransform.Component());
        if (node->Parent() != starttransnode->Parent() || node->Parent() != endtransnode->Parent())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x18b, RAD_SYM("RAD:DATA ERROR"), "In R14LinearPositionConstraintTouchInteract %s on actor %s: start or end transform do not have same parent as linear constraint actor. All three must have the same parent.", compid.componentname.String(), gamespace->ActorDisplayName(data.lookup.actorid));
    }

    comp.lockedposition = FLT_MAX;
    comp.prevpct = -FLT_MAX;
    if (!data.flags.True(SncaComponentData::SProperties::eDisableOnInit))
        MoveToPosInternal(comp, data.startprogress, 1);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14LinearPositionConstraintCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14LinearPositionConstraintCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.physics.Valid());
    RAD_ASSERT(constraintid != ~0ull);
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    solver.RegisterConstraintBodyPair(constraintid, SR14ConstraintUtils::ParentChildConstraintBodyPair(ci), hcomp);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14LinearPositionConstraintCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14LinearPositionConstraintCI &ci = components.Get(hcomp);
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
}
}

namespace NRadEngine { namespace NRadGame {
int CR14LinearPositionConstraintCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14LinearPositionConstraintCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
C3Vector CR14LinearPositionConstraintCS::MoveToPosInternal(SR14LinearPositionConstraintCI &ci, float alongaxis, unsigned int warp)
{
    const SR14LinearPositionConstraintCD::SProperties data = (*datatable)[ci.dataidx];
    const C3Vector constraintstartpos = StartPosition(GameSpaceMT(), ci, data);
    const C3Vector constraintendpos = EndPosition(GameSpaceMT(), ci, data);
    const C3Vector axis = constraintendpos - constraintstartpos;
    const C3Vector targetpos = constraintstartpos + axis * alongaxis;
    return MoveToPosInternal(ci, targetpos, warp);
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector CR14LinearPositionConstraintCS::MoveToPosInternal(SR14LinearPositionConstraintCI &ci, C3Vector targetpos, unsigned int warp)
{
    const SR14LinearPositionConstraintCD::SProperties data = (*datatable)[ci.dataidx];
    const C3Vector startpos = StartPosition(GameSpaceMT(), ci, data);
    const C3Vector endpos = EndPosition(GameSpaceMT(), ci, data);
    const C3Vector axis = endpos - startpos;
    const float axismag = axis.Mag();
    RAD_ASSERT(axismag > 0.0f);
    if (axismag <= 0.0f)
        return startpos;

    const C3Vector axisdir = axis * (1.0f / axismag);
    float pct;
    if (ci.lockedposition == FLT_MAX)
        pct = PctAlongAxis(startpos, axisdir, targetpos, axismag);
    else
        pct = ci.lockedposition;
    const C3Vector currentpos = SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, ci.parentnode).T();
    const C3Vector closestposonaxis = startpos + axis * pct;
    if ((currentpos - closestposonaxis).SquaredMag() < 1.1920929e-07f)
        return closestposonaxis;

    RAD_ASSERT(ci.physics.Valid());
    CPhysicsCS::MT *phycs = ci.physics.ComponentSystem<CPhysicsCS>();
    const SCompactPoolHandle phycomp = ci.physics.Component();
    if (warp)
        phycs->DeferredSetForceWarp(phycomp, 1);
    const unsigned int integrates = ci.physics.Valid() ? phycs->IntegrationEnabled(phycomp) : 0;
    if (warp || !integrates) {
        CTransfQ localtoworld(C3Vector(0.0f));
        {
            CTransfQ localtoparent = SR14ConstraintUtils::ParentChildConstraintCalcLocal(ci.parenttransform, ci.transform_, ci.parentnode);
            localtoparent.SetT(closestposonaxis);
            const CTransfQ parenttoworld = SR14ConstraintUtils::ParentChildConstraintParentToWorld(ci.parenttransform, ci.transform_, ci.parentnode);
            localtoworld = CTransfQ::Combine(localtoparent, parenttoworld);
        }
        {
            CTransformCS::MT *transformcs = ci.transform_.ComponentSystem<CTransformCS>();
            const SCompactPoolHandle transformhcomp = ci.transform_.Component();
            const CTransfQ worldtoparent = transformcs->ComputeWorldToParentTransfQ(transformhcomp);
            const CTransfQ newlocaltoparent = CTransfQ::Combine(localtoworld, worldtoparent);
            transformcs->DeferredSetLocalPosition(transformhcomp, newlocaltoparent.T());
        }
    } else {
        const C3Vector localdelta = closestposonaxis - currentpos;
        const float idt = GameSpaceClock()->InverseDelta();
        const C3Vector localvelocity = localdelta * idt;
        PH_VALIDATE(localvelocity);
        const CTransfQ parenttoworld = SR14ConstraintUtils::ParentChildConstraintParentToWorld(ci.parenttransform, ci.transform_, ci.parentnode);
        phycs->DeferredSetWorldVelocity(phycomp, localvelocity * parenttoworld.R());
    }
    ci.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(ci.interactoutput.Component(), pct);
    return closestposonaxis;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14LinearPositionConstraintCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    if (!datatable)
        return 0;
    components.Initialize(datatable->Used(), *mspace);
    CR14TouchInteractCS *touchcs = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    return InitializeComponentsFromData(datatable, components, &CR14LinearPositionConstraintCS::InitR14LinearPositionConstraintCI, &touchcs);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14LinearPositionConstraintCS::Reinitialize(SCompactPoolHandle hcomp, CComponentHandle<CPhysicsCS> &newphysics, CComponentHandle<CPhysicsCS> &newparentphysics, C3Vector startposworld, C3Vector starttoendworld) {
    SR14LinearPositionConstraintCI &ci = components.Get(hcomp);
    ci.lockedposition = 3.402823466e+38f;
    ci.type = static_cast<SR14LinearPositionConstraintCD::ELinearPositionConstraintType>(2);
    ci.starttransform.Invalidate();
    ci.endtransform.Invalidate();
    ci.physics = newphysics;
    ci.transform_.Find(ci.physics, kEmptySymbol);
    ci.parentphysics = newparentphysics;
    ci.parentnode = nullptr;
    if (ci.parentphysics.Valid()) {
        ci.parenttransform.Find(ci.parentphysics, kEmptySymbol);
        CTransfQ worldtoparent = ci.parenttransform.ComponentSystem<CTransformCS>()->ComputeWorldToLocalTransfQ(ci.parenttransform.Component());
        ci.starttoend = worldtoparent.R() * starttoendworld;
        ci.dynstartpos = startposworld * worldtoparent;
    } else {
        ci.parenttransform.Invalidate();
        ci.starttoend = starttoendworld;
        ci.dynstartpos = startposworld;
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14LinearPositionConstraintCS::Finalize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    rumble.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    gamepadactivateinput = SR14TouchInteractUtils::BindSinglePressInput(inputhandle, RAD_SYM("FaceButton3"), RAD_SYM("GamepadActivate"), (unsigned __int64)this);
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14LinearPositionConstraintCI &ci = components.entries[i];
        const SR14LinearPositionConstraintCD::SProperties &cd = (*datatable)[ci.dataidx];
        const C3Vector startpos = StartPosition(gamespace, ci, cd);
        const C3Vector endpos = EndPosition(gamespace, ci, cd);
        if (startpos.IsEqualZ(endpos, 0.001f))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14linearpositionconstraintcs.cpp", 0x285, RAD_SYM("RAD:DATA ERROR"), "'%s' / '%s' has a start and end position that are at the same location.", cd.lookup.actornodeid.String(), cd.lookup.name.String());
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {

int CR14LinearPositionConstraintCS::RemoveReferences()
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
int CR14LinearPositionConstraintCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14LinearPositionConstraintCS::OnEnabledBeforeComponents()
{
    RegisterConstraint();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14LinearPositionConstraintCS::OnDisabledAfterComponents() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (constraintid != ~0ull) {
        solver.UnregisterConstraint(constraintid);
        constraintid = ~0ull;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14LinearPositionConstraintCS::MoveToPos(SCompactPoolHandle comp, float alongaxis, unsigned int warp) {
    SR14LinearPositionConstraintCI &ci = components.Get(comp);
    MoveToPosInternal(ci, alongaxis, warp);
}
void CR14LinearPositionConstraintCS::MoveToPos(SCompactPoolHandle comp, C3Vector targetpos, unsigned int warp) {
    SR14LinearPositionConstraintCI &ci = components.Get(comp);
    MoveToPosInternal(ci, targetpos, warp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14LinearPositionConstraintCS::LockToPos(SCompactPoolHandle comp, float pos) {
    components.Get(comp).lockedposition = pos;
    MoveToPos(comp, pos, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14LinearPositionConstraintCS::Unlock(SCompactPoolHandle hcomp) { components.Get(hcomp).lockedposition = 3.402823466e+38f; }
}}

namespace NRadEngine {
extern const float kLCNoise1Freq;
extern const float kLCNoise2Freq;
extern const float kLCNoise3Freq;
extern const float kLCVelocityScalar;
extern const float kLCMinVelocity;
extern const float kLCExtentVelocityScalar;
extern const float kLCExtentMinVelocity;
extern const float kLCExtentDuration;
namespace NRadGame {
void CR14LinearPositionConstraintCS::UpdateAfterPlayer()
{
    CInputCS::MT *inputcs = inputhandle.ComponentSystem<CInputCS>();
    const unsigned int activatepressed = inputcs->Pressed(inputhandle.Component(), (unsigned __int64)this, gamepadactivateinput, nullptr);
    if (activatepressed) {
        for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
            SR14LinearPositionConstraintCI &comp = components.entries[i];
            C3Vector playerpos(0.0f);
            C3Vector playerlook(0.0f);
            CComponentHandle<CR14PlayerNavCS> holder;
            holder.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
            SR14TouchInteractUtils::PlayerPosLookDirLevelSpace(holder, gamespace, playerpos, playerlook);
            const unsigned int looking = SR14TouchInteractUtils::IsPlayerLookingAtTransform(comp.transform_, playerpos, playerlook);
            if (looking) {
                const float currentoutput = comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->OutputValue(comp.interactoutput.Component());
                if (currentoutput < 0.5f)
                    MoveToPosInternal(comp, 1.0f, 1);
                else
                    MoveToPosInternal(comp, 0.0f, 1);
            }
        }
    }

    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14LinearPositionConstraintCI &comp = components.entries[i];
        const SR14LinearPositionConstraintCD::SProperties data = (*datatable)[comp.dataidx];
        const C3Vector pos = SR14ConstraintUtils::ParentChildConstraintCalcLocal(comp.parenttransform, comp.transform_, comp.parentnode).T();
        const C3Vector startpos = StartPosition(GameSpaceMT(), comp, data);
        const C3Vector endpos = EndPosition(GameSpaceMT(), comp, data);
        const C3Vector axis = endpos - startpos;
        const float axismag = axis.Mag();
        const C3Vector axisdir = axis * (1.0f / axismag);
        const float pct = CMath::Clamp<float>(PctAlongAxis(startpos, axisdir, pos, axismag), 0.0f, 1.0f);
        comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(comp.interactoutput.Component(), pct);

        if (comp.prevpct < 0.0f)
            comp.prevpct = pct;
        const C3Vector prevpos = startpos + axisdir * comp.prevpct;
        const unsigned int minlimit = comp.prevpct > 0.01f && pct <= 0.01f;
        const unsigned int maxlimit = comp.prevpct < 0.99f && pct >= 0.99f;
        comp.prevpct = pct;

        const unsigned int touchvalid = tics && tics->IsComponentValid(comp.touch);
        const unsigned int held = touchvalid && tics->Held(comp.touch);
        const CPhBody *body = nullptr;
        if (held)
            body = tics->PhBody(comp.touch);
        else {
            CPhTarget bodytgt = comp.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody(comp.physics.Component());
            body = bodytgt.ResolveBody();
        }
        const float vel = body ? body->Velocity().Mag() : 0.0f;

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
                    const float delta = (prevpos - pos).Mag();
                    const float speedscale = CMath::Max(vel, kLCMinVelocity);
                    const float amplitude = (minlimit || maxlimit) ? 0.0f : CMath::Saturate(speedscale * kLCVelocityScalar);
                    CR14RumbleCS::Noise(delta, amplitude, kLCNoise1Freq, kLCNoise2Freq, kLCNoise3Freq, comp.rumblesamples);
                    rcs->DeferredUpdateShake(rumble.Component(), comp.shakeid.Get(), leftarm ? &comp.rumblesamples : nullptr, leftarm ? nullptr : &comp.rumblesamples);
                }
                if (minlimit || maxlimit) {
                    SR14RumbleData sdata;
                    sdata.seconds = kLCExtentDuration;
                    sdata.priority = 10;
                    const float amplitude = CMath::Saturate(CMath::Max(vel, kLCExtentMinVelocity) * kLCExtentVelocityScalar);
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
    }
}
}
}
