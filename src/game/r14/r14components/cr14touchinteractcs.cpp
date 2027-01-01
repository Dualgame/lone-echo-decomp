#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "physics/cphid.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "numerics/c3vector.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "numerics/ctransf.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "game/cncagame.h"
#include "numerics/cmath.h"
#include "physics/cphbody.h"
#include "simulation/cclock.h"
#include "error/cerrmsg.h"
#include "physics/cphgeo.h"
#include "components/cphysicscs.h"
#include "numerics/cquaternion.h"
#include "game/cgamesavestream.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/cstreamtable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14approxphysicssimcs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohandtouchtypecs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14translatetohandtouchtypecs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitTouchInteractCI {
public:
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::CPhysicsCS * pcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitTouchInteractCI) == 16, "sizeof NRadEngine::NRadGame::SInitTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitTouchInteractCI, tcs) == 0, "offsetof NRadEngine::NRadGame::SInitTouchInteractCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitTouchInteractCI, pcs) == 8, "offsetof NRadEngine::NRadGame::SInitTouchInteractCI::pcs");
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine {
int NRadGame::SR14TouchInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(moveablepriority);
    s.Copy(lastattachedarm);
    s.Copy(lastdetachedarm);
    s.Copy(lastheldworldpos);
    s.Copy(lastholder);
    if (s.Saving()) {
        auto saveflags = flags;
        saveflags.Clear(3);
        s.Copy(saveflags);
    } else s.Copy(flags);
    return 0;
}
}

namespace NRadEngine {
namespace NRadGame {
CR14TouchInteractCS::CR14TouchInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components(), querytable(), defaultconstriantid((unsigned __int64)-1), player() {}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14TouchInteractCS::~CR14TouchInteractCS() {}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14TouchInteractCS::InitR14TouchInteractCI(SR14TouchInteractCI &comp, const SR14TouchInteractCD::SProperties &data, SComponentID compid,
                                                SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context) {
    const SInitTouchInteractCI *init = static_cast<const SInitTouchInteractCI *>(context);
    comp.dataidx = dataidx;
    comp.moveablepriority = data.moveablepriority;
    SCompactPoolHandle th = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(th))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14touchinteractcs.cpp", 119, RAD_SYM("RAD:DATA ERROR"),
                                          "Could not find Transform on %s required by R14TouchInteract", gamespace->ActorDisplayName(data.lookup.actorid));
    comp.transform.Set(init->tcs->GetMT(), th);
    SCompactPoolHandle ph = init->pcs->Component(compid.actor, kEmptySymbol);
    if (!init->pcs->IsComponentValid(ph))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14touchinteractcs.cpp", 127, RAD_SYM("RAD:DATA ERROR"),
                                          "Could not find Physics on %s required by R14TouchInteract", gamespace->ActorDisplayName(data.lookup.actorid));
    comp.physics.Set(init->pcs->GetMT(), ph);
    comp.querydistance = data.distancequery;
    C3Vector curlocalpos = init->tcs->LocalTransform(comp.transform.Component()).T();
    if (0.0f != data.distancequery) {
        SQuery q;
        q.handle = hcomp;
        q.prevlocalpos = curlocalpos;
        querytable.Grow(q);
    }
    comp.lastheldworldpos = curlocalpos * ComputeParentToWorldTransfQ(hcomp);
    EnableDefaultUpdate(hcomp, 1, 0);
    comp.flags.SetTo(0x100, 1);
    comp.flags.SetTo(8, data.flags.True(8));
    comp.flags.SetTo(0x200, data.flags.True(0x10));
    comp.objdata.gamespace = gamespace->LevelName();
    return 0;
}
}
}

namespace NRadEngine {
void NRadGame::CR14TouchInteractCS::AddRemoveToQueryTable(SCompactPoolHandle component, float distance)
{
    if (!querytable.data.allocator)
        return;
    SR14TouchInteractCI &ci = components.Get(component);
    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i <= querytable.LastUsed(); ++i) {
        if (querytable.InUse(i) && SCompactPoolHandle::Compare(querytable[i].handle, component) == 0) {
            idx = i;
            break;
        }
    }
    if (distance == 0.0f) {
        if (idx != (unsigned __int64)-1)
            querytable.Free(idx);
    } else if (idx == (unsigned __int64)-1) {
        C3Vector localpos = C3Vector::zero;
        CTransformCS *transcs = ci.transform.compsys;
        if (transcs)
            localpos = transcs->LocalTransform(ci.transform.comp).T();
        SQuery q;
        q.handle = component;
        q.prevlocalpos = localpos;
        querytable.Grow(q);
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::OnComponentEnabled(SCompactPoolHandle hcomponent) { AddRemoveToQueryTable(hcomponent, components.Get(hcomponent).querydistance); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::OnComponentDisabled(SCompactPoolHandle h) {
    CComponentSystem::OnComponentDisabled(h);
    SR14TouchInteractCI& ci = components.Get(h);
    AddRemoveToQueryTable(h, 0.f);
    if (ci.Held() && ci.holder.Valid()) {
        CR14PlayerNavCS* nav = ci.holder.ComponentSystem<CR14PlayerNavCS>();
        if (ci.heldbyarm[eLeftArm]) nav->DeferredForceReleaseHeldObject(ci.holder.Component(), eLeftArm, 1);
        if (ci.heldbyarm[eRightArm]) nav->DeferredForceReleaseHeldObject(ci.holder.Component(), eRightArm, 1);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::EnableIntegration(SCompactPoolHandle h, unsigned int enable) {
    CLocalComponentHandle<CPhysicsCS> &physics = components.Get(h).physics;
    physics.compsys->DeferredEnableIntegration(physics.comp, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14TouchInteractCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitTouchInteractCI init;
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    querytable.Initialize(0x1000, CMemoryContext::CurrentPtr());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14TouchInteractCS::InitR14TouchInteractCI, &init));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    player.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractCS::RemoveReferences() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (defaultconstriantid != ~0ull) {
        solver.UnregisterConstraint(defaultconstriantid);
        defaultconstriantid = ~0ull;
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractCS::Shutdown() {
    querytable.Shutdown();
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::OnEnabledBeforeComponents() { RegisterConstraints(); }
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::OnDisabledAfterComponents() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (defaultconstriantid != ~0ull) {
        solver.UnregisterConstraint(defaultconstriantid);
        defaultconstriantid = ~0ull;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::RegisterConstraints() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(GameSpaceMT());
    if (defaultconstriantid == (unsigned __int64)-1)
        defaultconstriantid = solver.RegisterConstraint(this, &CR14TouchInteractCS::DefaultHoldConstraint);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::UpdateBeforePhysics(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SPlayerState &) {}
}}

namespace NRadEngine {
extern const unsigned __int64 kBreakGripWhenHeldObjectStrained;
void NRadGame::CR14TouchInteractCS::UpdateAfterPhysics(SCompactPoolHandle component)
{
    SR14TouchInteractCI &comp = components.Get(component);
    CPhBody *body = PhTarget(component).ResolveBody();
    if (kBreakGripWhenHeldObjectStrained && body) {
        if (CMath::Abs(body->volstrain) > 0.1f) {
            ++comp.strainedframes;
            if (comp.strainedframes >= 30) {
                if (comp.holder.Valid()) {
                    CR14PlayerNavCS *nav = comp.holder.ComponentSystem<CR14PlayerNavCS>();
                    if (comp.heldbyarm[eLeftArm])
                        nav->DeferredForceReleaseHeldObject(comp.holder.Component(), eLeftArm, 0);
                    if (comp.heldbyarm[eRightArm])
                        nav->DeferredForceReleaseHeldObject(comp.holder.Component(), eRightArm, 0);
                }
            }
        } else {
            comp.strainedframes = 0;
        }
    }
    comp.lastheldworldpos = ComputeLocalToWorldTransfQ(component).T();
}
}

namespace NRadEngine {
void NRadGame::CR14TouchInteractCS::UpdateEndOfFrame()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        SR14TouchInteractCI & comp = components.entries[i];
        comp.holdingtime += gamespace->Clock()->timedelta;
        comp.flags.SetTo(1, 0);
    }

    unsigned __int64 used = querytable.LastUsed();
    for (unsigned __int64 i = 0; i <= used; ++i)
    {
        if (!querytable.InUse(i))
            continue;
        SR14TouchInteractCI & comp = components.Get(querytable[i].handle);
        CTransformCS * cs = comp.transform.compsys;
        querytable[i].prevlocalpos = cs->LocalPosition(comp.transform.Component());
    }
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::FindClosestGrabbable(SR14TouchInteractQuery &query) const {
    unsigned int found = 0;
    SCompactPoolHandle foundhandle;
    for (unsigned __int64 i = 0, used = querytable.LastUsed(); i <= used; ++i) {
        if (!querytable.InUse(i))
            continue;
        SR14TouchInteractCI &comp = components.Get(querytable[i].handle);
        if (comp.Held())
            continue;
        const CTransformCS::MT *transcs = comp.transform.ComponentSystem<CTransformCS>();
        const CTransfQ worldtoparent = ComputeWorldToParentTransfQ(querytable[i].handle);
        const C3Vector querypos = query.pos * worldtoparent;
        const C3Vector interactpos = transcs->LocalPosition(comp.transform.Component());
        const C3Vector interactprevpos = querytable[i].prevlocalpos;
        const C3Vector interactdelta = interactpos - interactprevpos;
        const float t = CMath::Saturate(C3Vector::Dot(interactdelta, querypos - interactprevpos));
        const C3Vector closestpos = interactprevpos + interactdelta * t;
        const float distsq = (querypos - closestpos).SquaredMag();
        float querydistsqr = QueryDistance(querytable[i].handle);
        querydistsqr *= querydistsqr;
        if (distsq < querydistsqr) {
            found = 1;
            if (distsq < query.founddistsq) {
                foundhandle = querytable[i].handle;
                query.founddistsq = distsq;
            }
        }
    }
    if (found)
        query.handle.Set(const_cast<CR14TouchInteractCS::MT *>(GetMT()), foundhandle);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::FindClosestGrabbableGlobal(CncaGameSpace::MT *gs, SR14TouchInteractQuery &query) {
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14TouchInteractCS::MT *> tics(mparms);
    gs->GlobalFindComponentSystemMT<CR14TouchInteractCS>(&tics);
    for (unsigned __int64 i = 0, used = tics.Used(); i < used; ++i)
        tics[i]->FindClosestGrabbable(query);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::ForceWarpPhysics(SCompactPoolHandle h) {
    SR14TouchInteractCI &ci = components.Get(h);
    ci.physics.ComponentSystem<CPhysicsCS>()->DeferredSetForceWarp(ci.physics.Component(), 1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::DefaultHoldConstraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt) {
    CR14TouchInteractCS *cs = static_cast<CR14TouchInteractCS *>(ctxt.context);
    SR14TouchInteractCI &ci = cs->components.Get(ctxt.handle);
    SR14ConstraintUtils::CBodyLock body(ctxt.solver, cs->PhTarget(ctxt.handle).Id());
    if (ci.heldbyarm[eLeftArm] || ci.heldbyarm[eRightArm]) {
        CPhId lefthandbodyid = SR14ConstraintUtils::GrabbingHandBodyId(*ctxt.playerdata, eLeftArm);
        CPhId righthandbodyid = SR14ConstraintUtils::GrabbingHandBodyId(*ctxt.playerdata, eRightArm);
        SR14ConstraintUtils::CBodyLock lefthandbody(ctxt.solver, lefthandbodyid);
        SR14ConstraintUtils::CBodyLock righthandbody(ctxt.solver, righthandbodyid);
        SR14ConstraintUtils::CBodyLock playerbody(ctxt.solver, ctxt.playerdata->headbody.Id());
        CLocalComponentHandle<CR14TouchInteractCS> thishandle;
        thishandle.Set(cs->GetMT(), ctxt.handle);
        SR14ConstraintUtils::SGrabConstraintState constraintstate;
        if (!SR14ConstraintUtils::SetupGrabConstraint(ci.heldbyarm[eLeftArm], ci.heldbyarm[eRightArm], constraintstate, ctxt.solver, thishandle, body, lefthandbody, righthandbody, *ctxt.playerdata, 1))
            return;
        unsigned int usedefaultupdate = cs->UseDefaultUpdateInternal(ci);
        constraintstate.canmoveobject = cs->CanPlayerMoveObject(ctxt.handle);
        if (constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintBothArms) {
            if (ci.overrideuseonetooneframe == cs->FrameNumber())
                cs->TwoHandOneToOneHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, playerbody);
            else if (usedefaultupdate)
                cs->TwoHandOneToOneHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, playerbody);
            else if (ci.impulse2w2htt.Valid())
                ci.impulse2w2htt.ComponentSystem<CR14ImpulseToHand2Way2HandTouchTypeCS>()->UnsafeGetST()->Constraint(*ctxt.solver, ci.impulse2w2htt.Component(), ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, lefthandbody, righthandbody);
        } else {
            if (!usedefaultupdate) {
                unsigned int hasinstalledtt = 0;
                unsigned int anyenabled = 0;
                if (ci.impulsett.Valid()) {
                    hasinstalledtt = 1;
                    anyenabled |= ci.impulsett.ComponentSystem<CR14ImpulseToHandTouchTypeCS>()->Enabled(ci.impulsett.Component());
                }
                if (ci.impulse2wtt.Valid()) {
                    hasinstalledtt = 1;
                    anyenabled |= ci.impulse2wtt.ComponentSystem<CR14ImpulseToHand2WayTouchTypeCS>()->Enabled(ci.impulse2wtt.Component());
                }
                if (ci.translatett.Valid()) {
                    hasinstalledtt = 1;
                    anyenabled |= ci.translatett.ComponentSystem<CR14TranslateToHandTouchTypeCS>()->Enabled(ci.translatett.Component());
                }
                if (ci.orienttt.Valid()) {
                    hasinstalledtt = 1;
                    anyenabled |= ci.orienttt.ComponentSystem<CR14OrientWithHandAroundAxisTouchTypeCS>()->Enabled(ci.orienttt.Component());
                }
                usedefaultupdate = hasinstalledtt && !anyenabled;
            }
            SR14ConstraintUtils::CBodyLock &handbody = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? lefthandbody : righthandbody;
            if (ci.overrideuseonetooneframe == cs->FrameNumber()) {
                cs->OneToOneHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
            } else if (ci.overrideusealwaysmoveplayerframe == cs->FrameNumber()) {
                cs->AlwaysMovePlayerHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
            } else if (usedefaultupdate) {
                if (constraintstate.canmoveobject)
                    cs->OneToOneHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
                else
                    cs->AlwaysMovePlayerHoldConstraint(ctxt.handle, ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
            } else {
                if (ci.impulsett.Valid())
                    ci.impulsett.ComponentSystem<CR14ImpulseToHandTouchTypeCS>()->UnsafeGetST()->Constraint(ci.impulsett.Component(), ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
                if (ci.impulse2wtt.Valid())
                    ci.impulse2wtt.ComponentSystem<CR14ImpulseToHand2WayTouchTypeCS>()->UnsafeGetST()->Constraint(ci.impulse2wtt.Component(), ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
                if (ci.translatett.Valid())
                    ci.translatett.ComponentSystem<CR14TranslateToHandTouchTypeCS>()->UnsafeGetST()->Constraint(ci.translatett.Component(), ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
                if (ci.orienttt.Valid())
                    ci.orienttt.ComponentSystem<CR14OrientWithHandAroundAxisTouchTypeCS>()->UnsafeGetST()->Constraint(ci.orienttt.Component(), ctxt.iter, ctxt.itercount, ctxt.prepass, *ctxt.playerdata, ctxt.shock, constraintstate, body, handbody);
            }
        }
    }
}
}
}
namespace NRadEngine {
namespace NRadGame {
float Error(CTransfQ candidate, CTransfQ groundtruth, const CStreamTable<CPhParticle> &dataparts)
{
    float sqerror = 0.0f;
    for (unsigned __int64 i = 0, used = dataparts.Used(); i < used; ++i)
    {
        C3Vector gtpos = dataparts[i].p * groundtruth;
        C3Vector candpos = dataparts[i].p * candidate;
        sqerror += (gtpos - candpos).SquaredMag();
    }
    return sqerror;
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector LeastErrorOffset(CQuaternion targetori, CTransfQ contestedtrans, const CStreamTable<CPhParticle> &dataparts) {
    C3Vector accerror = C3Vector::zero;
    for (unsigned __int64 i = 0, used = dataparts.Used(); i < used; ++i) {
        const C3Vector contestedpos = dataparts[i].p * contestedtrans;
        const C3Vector targetoripos = dataparts[i].p * targetori;
        accerror += contestedpos - targetoripos;
    }
    return (1.0f / dataparts.Used()) * accerror;
}
}
}
namespace NRadEngine {
extern const unsigned __int64 kPropsActBackOnPlayer;
extern const unsigned __int64 kOneToOneTouchTypeUseWorldSpaceOffset;
namespace NRadGame {
void CR14TouchInteractCS::OneToOneHoldConstraint(SCompactPoolHandle handle, unsigned __int64 iter, unsigned __int64 itercount, unsigned int prepass,
                                                  SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock,
                                                  SR14ConstraintUtils::SGrabConstraintState &constraintstate,
                                                  SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody) {
    SR14TouchInteractCI &ci = components.Get(handle);
    SR14TouchInteractCIOneToOneHoldConstraint &onetoone = ci.onetooneholdconstraint;
    if (iter == 0)
        onetoone.lasterr = 0.0f;
    const EArm arm = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? eLeftArm : eRightArm;
    unsigned int constraintcontested = SR14ConstraintUtils::SimpleContestedGrabTest(body, constraintstate.attachgraboffsetlocal[arm], onetoone.lastgrabbedpos, 0.001f);
    playerdata.UpdateContested(arm, prepass, constraintcontested, gamespace);
    body.GoToDynamicFromFixed();
    unsigned int movehand = !prepass && constraintstate.canmoveplayer && kPropsActBackOnPlayer && (int)playerdata.anchor == (int)constraintstate.grabbingarm;
    unsigned int moveobject = !movehand && playerdata.handflags[arm].False(4);
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    CTransfQ handtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
    CTransfQ bodytargetifmoving(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!kOneToOneTouchTypeUseWorldSpaceOffset) {
        handtrans = SR14ConstraintUtils::ApplyDeltaFromLatestToAttach(constraintstate.ghosthandxform[arm], constraintstate.attachhandtrans[arm], constraintstate.latesthandtrans[arm]);
        bodytargetifmoving = CTransfQ::Combine(constraintstate.attachheldbodytohand[arm], handtrans);
    } else {
        const CTransfQ handwithoffsets(constraintstate.ghosthandxform[arm].T() - constraintstate.latestattachtohandworld[arm],
                                 constraintstate.ghosthandxform[arm].R() * constraintstate.latestattachtohandworldr[arm].Inverse(), 1.0f);
        bodytargetifmoving = CTransfQ::Combine(constraintstate.attachheldbodytohand[arm], handwithoffsets);
    }
    if (movehand && constraintstate.canmoveplayer) {
        float err = 0.0f;
        {
        CQuaternion targetori = bodytargetifmoving.R();
        const SPhGeoFull &full = body.body->BodyData().geo.Full();
        C3Vector newbodypos = LeastErrorOffset(targetori, body.Frame(0), full.particles);
        CTransfQ newbodytrans(newbodypos, targetori, 1.0f);
        err = Error(newbodytrans, body.Frame(0), full.particles);
        body.Project(newbodytrans);
        }
        if (0.0f < onetoone.lasterr && err <= onetoone.lasterr) {
            CTransfQ newhandtrans = CTransfQ::Combine(constraintstate.attachheldbodytohand[arm].Inverse(), body.Frame(0));
            if (kOneToOneTouchTypeUseWorldSpaceOffset)
                newhandtrans.SetT(newhandtrans.T() + constraintstate.latestattachtohandworld[arm]);
            handbody.Project(newhandtrans);
        }
        onetoone.lasterr = err;
    } else if (moveobject) {
        body.Project(bodytargetifmoving);
    }
    body.GoToFixedFromDynamic();
    onetoone.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[arm], 1);
}
}
}
namespace NRadEngine {
extern const unsigned __int64 kPropsActBackOnPlayer;
namespace NRadGame {
void CR14TouchInteractCS::TwoHandOneToOneHoldConstraint(SCompactPoolHandle handle, unsigned __int64 iter, unsigned __int64 itercount, unsigned int prepass,
                                                  SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock,
                                                  SR14ConstraintUtils::SGrabConstraintState &constraintstate,
                                                  SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &playerbody) {
    SR14TouchInteractCI &ci = components.Get(handle);
    SR14TouchInteractCIOneToOneHoldConstraint &onetoone = ci.onetooneholdconstraint;
    if (iter == 0)
        onetoone.lasterr = 0.0f;
    unsigned int constraintcontested = SR14ConstraintUtils::SimpleContestedGrabTest(body, constraintstate.attachgraboffsetlocal[eLeftArm], onetoone.lastgrabbedpos, 0.005f);
    playerdata.UpdateContested(eLeftArm, prepass, constraintcontested, gamespace);
    unsigned int moveplayer = !prepass && constraintstate.canmoveplayer && kPropsActBackOnPlayer;
    unsigned int moveobject = !moveplayer && playerdata.handflags[eLeftArm].False(4);
    CQuaternion bodytargetori;
    {
    CTransfQ handtransleft = constraintstate.ghosthandxform[eLeftArm];
    CTransfQ handtransright = constraintstate.ghosthandxform[eRightArm];
    C3Vector desiredaxis = (handtransright.T() - handtransleft.T()).Normalized();
    CTransfQ projectleft = CTransfQ::Combine(constraintstate.attachheldbodytohand[eLeftArm], handtransleft);
    CTransfQ projectright = CTransfQ::Combine(constraintstate.attachheldbodytohand[eRightArm], handtransright);
    C3Vector leftprojectedrighthandpos = CTransfQ::Combine(constraintstate.attachheldbodytohand[eRightArm].Inverse(), projectleft).T();
    C3Vector rightprojectedlefthandpos = CTransfQ::Combine(constraintstate.attachheldbodytohand[eLeftArm].Inverse(), projectright).T();
    C3Vector leftprojectaxis = (leftprojectedrighthandpos - handtransleft.T()).Normalized();
    C3Vector rightprojectaxis = (handtransright.T() - rightprojectedlefthandpos).Normalized();
    CQuaternion rotateleftprojectiontoaxis(leftprojectaxis, desiredaxis);
    CQuaternion rotaterightprojectiontoaxis(rightprojectaxis, desiredaxis);
    CQuaternion rotatedprojectleftori = rotateleftprojectiontoaxis * projectleft.R();
    CQuaternion rotatedprojectrightori = rotaterightprojectiontoaxis * projectright.R();
    bodytargetori = CQuaternion::Slerp(0.5f, rotatedprojectleftori, rotatedprojectrightori);
    }
    CTransfQ bodytargetifmoving(body.Frame(0).T(), bodytargetori, 1.0f);
    C3Vector leftattachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[eLeftArm], 0);
    C3Vector rightattachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[eRightArm], 0);
    C3Vector attachcenter = leftattachgrabpos + 0.5f * (rightattachgrabpos - leftattachgrabpos);
    C3Vector lefthandpos = constraintstate.ghosthandxform[eLeftArm].T();
    C3Vector righthandpos = constraintstate.ghosthandxform[eRightArm].T();
    C3Vector handcenter = constraintstate.ghosthandxform[eLeftArm].T() + 0.5f * (righthandpos - lefthandpos);
    C3Vector delta = handcenter - attachcenter;
    bodytargetifmoving.SetT(bodytargetifmoving.T() + delta);
    PH_VALIDATE(bodytargetifmoving.T());
    PH_VALIDATE(bodytargetifmoving.R());
    if (moveplayer && constraintstate.canmoveplayer) {
        float err = 0.0f;
        {
        const SPhBodyData &bodydata = body.body->BodyData();
        const SPhGeoFull &full = bodydata.geo.Full();
        C3Vector newbodypos = LeastErrorOffset(bodytargetifmoving.R(), body.Frame(0), full.particles);
        CTransfQ newbodytrans(newbodypos, bodytargetifmoving.R(), 1.0f);
        err = Error(newbodytrans, body.Frame(0), full.particles);
        body.Project(newbodytrans);
        }
        if (0.0f < onetoone.lasterr && err <= onetoone.lasterr) {
            C3Vector playerdelta = attachcenter - handcenter;
            CTransfQ newplayertrans = playerbody.Frame(0);
            newplayertrans.SetT(newplayertrans.T() + playerdelta);
            playerbody.Project(newplayertrans);
        }
        onetoone.lasterr = err;
    } else if (moveobject) {
        body.Project(bodytargetifmoving);
    }
    body.GoToFixedFromDynamic();
    onetoone.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[eLeftArm], 1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::AlwaysMovePlayerHoldConstraint(SCompactPoolHandle handle, unsigned __int64, unsigned __int64, unsigned int prepass,
                                                         SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock,
                                                         SR14ConstraintUtils::SGrabConstraintState &constraintstate,
                                                         SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody) {
    const EArm arm = (EArm)(constraintstate.grabbingarm != 0);
    playerdata.UpdateContested(arm, prepass, 1, gamespace);
    unsigned int movehand = !prepass && constraintstate.canmoveplayer && (int)playerdata.anchor == (int)constraintstate.grabbingarm;
    unsigned int moveobject = 0;
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    if (movehand && constraintstate.canmoveplayer) {
        CTransfQ parentworld;
        if (body.Valid()) {
            body.GoToDynamicFromFixed();
            parentworld = body.Frame(0);
        } else {
            parentworld = TransformWorldImmediate(handle);
        }
        const C3Vector newhandpos = parentworld.T() + constraintstate.latestheldbodytohand[arm].Inverse().T() * parentworld.R();
        handbody.Project(CTransfQ(newhandpos, playerdata.handori[arm], 1.0f));
        if (body.Valid())
            body.GoToFixedFromDynamic();
    }
}
}
}

namespace NRadEngine {
extern const float kThrowVelTimeWindow;
extern const float kThrowAngVelTimeWindow;
extern const unsigned __int64 kCalcThrowVelFromCOM;
extern const float kDynamicThrowGripTheshold;
extern const float kDynamicThrowGripMin;
extern const float kDynamicThrowGripMax;
extern const float kDynamicThrowGripMultiplier;

namespace NRadGame {
void CR14TouchInteractCS::CalculateThrowVel(CR14PlayerNavCS::MT *pncs, SCompactPoolHandle holderhandle, EArm arm, const CTransfQ &deltagrabtrans,
                                            CPhBody *body, unsigned int dynamicgripoffset, C3Vector &velout, C3Vector &angvelout) {
    C3Vector linvel = pncs->HandVelWorld(holderhandle, arm, kThrowVelTimeWindow, 0);
    C3Vector angvel = pncs->HandAngVelWorld(holderhandle, arm, kThrowAngVelTimeWindow, 0);
    if (kCalcThrowVelFromCOM) {
        CTransfQS handtrans = pncs->FinalHandTransform(holderhandle, arm, 0);
        CTransfQ lastestgoal(handtrans.T(), handtrans.R(), 1.0f);
        lastestgoal.Prepend(deltagrabtrans);
        const C3Vector com = lastestgoal.T() + body->COMOffset() * lastestgoal.R();
        C3Vector r = com - handtrans.T();
        if (dynamicgripoffset && angvel.Mag() > kDynamicThrowGripTheshold * 0.0174532924f) {
            const float gripangle =
                CMath::Min(CMath::Max(angvel.Mag() * (1.0f / 90.0f) * kDynamicThrowGripMultiplier, kDynamicThrowGripMin * 0.0174532924f),
                           kDynamicThrowGripMax * 0.0174532924f);
            CQuaternion comrot;
            comrot.FromAngleAxis(gripangle, angvel.Normalized() * -1.0f);
            r = r * comrot;
        }
        linvel += C3Vector::Cross(angvel, r);
    }
    velout = linvel;
    angvelout = angvel;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::MoveToGrabbingHand(SCompactPoolHandle component) {
    if (CanPlayerMoveObject(component))
        UpdateToHandPos(component);
}
}}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14TouchInteractCS::ComputeParentToWorldTransfQ(SCompactPoolHandle h) const
{
    const SR14TouchInteractCI &ci = components.Get(h);
    return ci.transform.ComponentSystem<CTransformCS>()->ComputeParentToWorldTransfQ(ci.transform.Component());
}
}
}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14TouchInteractCS::ComputeWorldToParentTransfQ(SCompactPoolHandle component) const { return ComputeParentToWorldTransfQ(component).Inverse(); }
}}

namespace NRadEngine {
CTransfQ NRadGame::CR14TouchInteractCS::ComputeLocalToWorldTransfQ(SCompactPoolHandle hcomponent) const
{
    const NRadGame::SR14TouchInteractCI &comp = components.Get(hcomponent);
    return comp.transform.compsys->ComputeLocalToWorldTransfQ(comp.transform.Component());
}
}

namespace NRadEngine {
namespace NRadGame {

CTransfQ CR14TouchInteractCS::ComputeLevelToWorldTransfQ(SCompactPoolHandle hcomponent) const {
    const CPhBody *phbody = PhBody(hcomponent);
    CTransfQ leveltoworld = CTransfQ::identity;
    if (phbody && phbody->Context() && phbody->Context()->IsType<CComponentSystem>()) {
        const CComponentSystem *compsys = static_cast<const CComponentSystem *>(phbody->Context());
        const CncaGameSpace::MT *gs = compsys->GameSpaceMT();
        gs->ComputeLevelToWorld(leveltoworld);
    }
    return leveltoworld;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14TouchInteractCS::LocalTransform(SCompactPoolHandle component) const {
    const CLocalComponentHandle<CTransformCS> &transform = components.Get(component).transform;
    return transform.ComponentSystem<CTransformCS>()->LocalTransform(transform.Component());
}
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14TouchInteractCS::LocalPosition(SCompactPoolHandle cmpt) const { return LocalTransform(cmpt).T(); }
CQuaternion CR14TouchInteractCS::LocalOrientation(SCompactPoolHandle cmpt) const { return LocalTransform(cmpt).R(); }
}}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14TouchInteractCS::TransformWorldImmediate(SCompactPoolHandle component) const {
    const CPhBody *body = PhBody(component);
    if (!body)
        return CTransfQ::identity;
    return CTransfQ(body->PosImmediate(), body->OrientImmediate(), 1.0f);
}
}
}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14TouchInteractCS::TargetGameSpace(SCompactPoolHandle hcomponent) const { return components.Get(hcomponent).objdata.gamespace; }
}}

namespace NRadEngine {
CPhBody * NRadGame::CR14TouchInteractCS::PhBody(SCompactPoolHandle component) const
{
    return PhTarget(component).ResolveBody();
}
}

namespace NRadEngine {
namespace NRadGame {
CPhTarget CR14TouchInteractCS::PhTarget(SCompactPoolHandle component) const {
    SR14TouchInteractCI &ci = components.Get(component);
    if (ci.Held()) {
        CPhTarget target = ci.objdata.bodytgt;
        if (target.HasTarget())
            return target;
    }
    return ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody(ci.physics.Component());
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnableAveragedTwoHandGrab;
namespace NRadGame {
unsigned int CR14TouchInteractCS::SupportsTwoHandedGrab(SCompactPoolHandle component) const {
    if (!kEnableAveragedTwoHandGrab)
        return 0;
    CComponentHandle<CR14FrisbeeCS> frisbee;
    frisbee.Find(gamespace, ComponentOwner(component), kEmptySymbol);
    if (frisbee.Valid())
        return 0;
    SR14TouchInteractCI &ci = components.Get(component);
    if (CanPlayerCarryObject(component) || ci.impulse2w2htt.Valid())
        return 1;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14TouchInteractCS::UpdateLatestAttachOnlyOnDetach(SCompactPoolHandle component) const {
    SR14TouchInteractCI &ci = components.Get(component);
    if (GrabbedByArm(component, eLeftArm) && GrabbedByArm(component, eRightArm))
        return ci.impulse2w2htt.Valid() &&
               ci.impulse2w2htt.ComponentSystem<CR14ImpulseToHand2Way2HandTouchTypeCS>()->Enabled(ci.impulse2w2htt.Component());
    else if (Held(component))
        return ci.impulse2wtt.Valid() &&
               ci.impulse2wtt.ComponentSystem<CR14ImpulseToHand2WayTouchTypeCS>()->Enabled(ci.impulse2wtt.Component());
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
float CR14TouchInteractCS::PlayerToObjectMassRatioOverride(SCompactPoolHandle component) const {
    const SR14TouchInteractCI &ci = components.Get(component);
    float result = INFINITY;
    if (datatable) {
        const SR14TouchInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.flags.True(0x20))
            result = cd.playertoobjectmassratio;
    }
    return result;
}
}}
namespace NRadEngine {
 extern const float kBreakGrabAngle;}
namespace NRadEngine { namespace NRadGame {
float CR14TouchInteractCS::GripBreakAngle(SCompactPoolHandle component) const {
    const SR14TouchInteractCI &ci = components.Get(component);
    float result = kBreakGrabAngle;
    if (datatable) {
        const SR14TouchInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.flags.True(0x40))
            result = cd.gripbreakangle;
    }
    return result;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::DeferredSetLocalPosition(SCompactPoolHandle component, const C3Vector &pos) {
    CLocalComponentHandle<CTransformCS> &transform = components.Get(component).transform;
    RAD_ASSERT(transform.Valid());
    transform.ComponentSystem<CTransformCS>()->DeferredSetLocalPosition(transform.Component(), pos);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::DeferredSetLocalOrientation(SCompactPoolHandle component, const CQuaternion &ori) {
    CLocalComponentHandle<CTransformCS> &transform = components.Get(component).transform;
    transform.ComponentSystem<CTransformCS>()->DeferredSetLocalRotation(transform.Component(), ori);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::DeferredSetLocalTransform(SCompactPoolHandle component, const CTransfQ &trans) {
    CLocalComponentHandle<CTransformCS> &transform = components.Get(component).transform;
    RAD_ASSERT(transform.Valid());
    transform.ComponentSystem<CTransformCS>()->DeferredSetLocalTransform(transform.Component(), trans);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::DeferredEnableCollision(SCompactPoolHandle component, unsigned int enable) {
    CLocalComponentHandle<CPhysicsCS> &physics = components.Get(component).physics;
    physics.ComponentSystem<CPhysicsCS>()->DeferredEnableCollision(physics.Component(), enable, kEmptySymbol);
    physics.ComponentSystem<CPhysicsCS>()->DeferredEnableIntegration(physics.Component(), enable);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::AttachToHand(SCompactPoolHandle component, EArm arm, C3Vector attachpt, C3Vector attachnml, SR14TouchInteractCI::STarget target,
                                       CComponentHandle<CR14PlayerNavCS> hplayernav, unsigned int audio) {
    SR14TouchInteractCI &comp = components.Get(component);
    comp.heldbyarm[arm] = 1;
    comp.lastattachedarm = arm;
    comp.SetAttachedThisFrame(1);
    comp.holdingtime = 0.0f;
    comp.lastholder = comp.holder;
    comp.holder = hplayernav;
    comp.objdata = target;
    comp.staticartattachpt[arm] = attachpt;
    if (CanPlayerMoveObject(component) && comp.flags.True(0x40))
        EnableIntegration(component, 0);
    {
        CComponentHandle<CPhysicsCS> lookupphysics = CPhysicsCS::ComponentFromBody(PhBody(component));
        if (lookupphysics.Valid()) {
            CComponentHandle<CR14NoLinearVelocityUntilTouchedCS> nolinvel;
            nolinvel.Find(lookupphysics, kEmptySymbol);
            if (nolinvel.Valid())
                nolinvel.ComponentSystem<CR14NoLinearVelocityUntilTouchedCS>()->DeferredNotifyHeld(nolinvel.Component());
        }
    }
    if (audio) {
        if (arm == eLeftArm)
            gamespace->SendComponentEventGlobal(RAD_SYM("event_sound_hand_grab_left"), SActor((unsigned short)0xffff), kEmptySymbol);
        else if (arm == eRightArm)
            gamespace->SendComponentEventGlobal(RAD_SYM("event_sound_hand_grab_right"), SActor((unsigned short)0xffff), kEmptySymbol);
    }
    if (datatable) {
        SR14TouchInteractCD::SProperties &data = (*datatable)[comp.dataidx];
        EmitAttachHand(component);
        if (data.attachhandevent != kEmptySymbol) {
            SComponentEvent evt;
            evt.name = data.attachhandevent;
            if (data.flags.True(2))
                gamespace->SendComponentEventGlobal(evt);
            else
                gamespace->SendComponentEvent(evt);
        }
    }
    comp.strainedframes = 0;
    if (defaultconstriantid != (unsigned __int64)-1) {
        CR14GameplayConstraintSolver::MT *solver = GameSpaceMT()->GameMT<CR14Game>()->GameplayConstraintSolverMT();
        CPhBody *body = PhBody(component);
        CPhTarget tgt;
        if (body)
            tgt = body->Target();
        solver->RegisterConstraintBodyHand(defaultconstriantid, tgt, arm, component);
        SActor actor = ComponentOwner(component);
        comp.impulsett.Find(GameSpaceMT(), actor, kEmptySymbol);
        comp.impulse2wtt.Find(GameSpaceMT(), actor, kEmptySymbol);
        comp.translatett.Find(GameSpaceMT(), actor, kEmptySymbol);
        comp.orienttt.Find(GameSpaceMT(), actor, kEmptySymbol);
        comp.impulse2w2htt.Find(GameSpaceMT(), actor, kEmptySymbol);
    } else {
        RAD_ASSERT(false);
    }
    comp.graboffset.transform = AttachObjectToHandTransform(component, arm);
    comp.graboffset.transform.SetR(comp.graboffset.transform.R().Normalized());
    comp.graboffset.arm = arm;
    AddGrabOffset(component, comp.graboffset);
    RAD_ASSERT(comp.objdata.gamespace != kEmptySymbol);
}
}
}

namespace NRadEngine {
extern const float kApproxPhysicsSimReleaseSimTime;
namespace NRadGame {
void CR14TouchInteractCS::DetachFromHand(SCompactPoolHandle component, EArm arm, CTransfQ attachobjecttohand) {
    SR14TouchInteractCI &comp = components.Get(component);
    if (!comp.Held())
        return;
    RemoveAllGrabOffsets(component, arm);
    CPhBody *body = PhBody(component);
    if (defaultconstriantid != (unsigned __int64)-1) {
        CPhTarget tgt;
        if (body)
            tgt = body->Target();
        CR14GameplayConstraintSolver::MT *solver = GameSpaceMT()->GameMT<CR14Game>()->GameplayConstraintSolverMT();
        solver->UnregisterConstraintBodyHand(defaultconstriantid, tgt, arm, component);
    }
    CComponentHandle<CPhysicsCS> physicshandle;
    if (body)
        physicshandle = CPhysicsCS::ComponentFromBody(body);
    if (CanPlayerMoveObject(component)) {
        if (body) {
            body->ColExclude().Clear(5);
            comp.flags.Clear(0x80);
        }
        if (comp.flags.True(0x40))
            EnableIntegration(component, 1);
        if (body && UseDefaultUpdate(component)) {
            C3Vector linvel = C3Vector::zero;
            C3Vector angvel = C3Vector::zero;
            CalculateThrowVel(comp.holder.ComponentSystem<CR14PlayerNavCS>(), comp.holder.Component(), arm, attachobjecttohand, body, 0, linvel, angvel);
            body->ClearVelocity();
            body->SetAngularVelocity(angvel);
            body->SetVelocity(linvel, 0);
        }
    }
    if (physicshandle.Valid()) {
        CComponentHandle<CR14ApproxPhysicsSimCS> approxphyscomp;
        approxphyscomp.Find(physicshandle, kEmptySymbol);
        if (approxphyscomp.Valid())
            approxphyscomp.ComponentSystem<CR14ApproxPhysicsSimCS>()->DeferredSetTimeUntilCanUseSimpleMovement(approxphyscomp.Component(),
                                                                                                             kApproxPhysicsSimReleaseSimTime);
    }
    if (comp.Held())
        comp.SetReleasedThisFrame(1);
    comp.heldbyarm[arm] = 0;
    comp.lastdetachedarm = arm;
    comp.SetAttachedThisFrame(0);
    if (!comp.heldbyarm[arm == eLeftArm ? eRightArm : eLeftArm]) {
        comp.lastholder = comp.holder;
        comp.holder.Invalidate();
    }
    if (datatable) {
        SR14TouchInteractCD::SProperties &data = (*datatable)[comp.dataidx];
        EmitDetachHand(component);
        if (data.detachhandevent != kEmptySymbol) {
            SComponentEvent evt;
            evt.name = data.detachhandevent;
            if (data.flags.True(4))
                gamespace->SendComponentEventGlobal(evt);
            else
                gamespace->SendComponentEvent(evt);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::OverrideUseOneToOneThisFrame(SCompactPoolHandle component) {
    SR14TouchInteractCI &ci = components.Get(component);
    ci.overrideuseonetooneframe = FrameNumber();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::OverrideUseAlwaysMovePlayerThisFrame(SCompactPoolHandle component) {
    SR14TouchInteractCI &ci = components.Get(component);
    ci.overrideusealwaysmoveplayerframe = FrameNumber();
}
}}

namespace NRadEngine {
unsigned int NRadGame::CR14TouchInteractCS::CanPlayerMoveObject(SCompactPoolHandle handle) const
{
    const auto& ci = components.Get(handle);
    if (ci.flags.True(8)) return 1;
    if (ci.flags.True(16)) return 0;
    if (player.Valid()) {
        const CPhBody* body = PhTarget(handle).ResolveBody();
        if (body) {
            auto* nav = player.ComponentSystem<CR14PlayerNavCS>();
            return nav->CanMoveBody(player.Component(), *body);
        }
    }
    return 1;
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14TouchInteractCS::CanPlayerCarryObject(SCompactPoolHandle h) const {
    const unsigned int canmove = CanPlayerMoveObject(h);
    const unsigned int usedefault = UseDefaultUpdate(h);
    return canmove && usedefault;
}
}}

namespace NRadEngine {
void NRadGame::CR14TouchInteractCS::UpdateToHandPos(SCompactPoolHandle component)
{
    SR14TouchInteractCI& ci = components.Get(component);
    if (ci.heldbyarm[eLeftArm] && ci.heldbyarm[eRightArm]) return;
    EArm holdingarm = ci.heldbyarm[eLeftArm] ? eLeftArm : eRightArm;
    CTransfQS handtransf(HandParentTransform(component, holdingarm));
    CTransfQ goal(handtransf.T(), handtransf.R(), 1.0f);
    const CR14PlayerNavCS::MT* playercs = ci.holder.ComponentSystem<CR14PlayerNavCS>();
    goal.Prepend(playercs->GrabOffset(ci.holder.Component(), holdingarm));
    DeferredSetLocalTransform(component, goal);
}
}

namespace NRadEngine { namespace NRadGame {
CLocalComponentHandle<CPhysicsCS> CR14TouchInteractCS::Physics(SCompactPoolHandle component) const { return components.Get(component).physics; }
}}

namespace NRadEngine { namespace NRadGame {
CLocalComponentHandle<CTransformCS> CR14TouchInteractCS::Transform(SCompactPoolHandle component) const { return components.Get(component).transform; }
}}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14TouchInteractCS::HandWorldTransform(SCompactPoolHandle component, EArm arm) const {
    SR14TouchInteractCI &ci = components.Get(component);
    const CR14PlayerNavCS::MT *playercs = ci.holder.ComponentSystem<CR14PlayerNavCS>();
    if (playercs) {
        CTransfQS righthandtrans = playercs->FinalRightHandTransform(ci.holder.Component(), 1);
        CTransfQS lefthandtrans = playercs->FinalLeftHandTransform(ci.holder.Component(), 1);
        CTransfQS handtrans = arm == eLeftArm ? lefthandtrans : righthandtrans;
        return CTransfQ(handtrans.T(), handtrans.R(), 1.0f);
    }
    RAD_ASSERT(false);
    return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14TouchInteractCS::HandParentTransform(SCompactPoolHandle component, EArm arm) const {
    return CTransfQ::Combine(HandWorldTransform(component, arm), ComputeWorldToParentTransfQ(component));
}
}
}

namespace NRadEngine {
CTransfQ NRadGame::CR14TouchInteractCS::AttachObjectToHandTransform(SCompactPoolHandle component, NRadGame::EArm arm) const
{
    NRadGame::SR14TouchInteractCI & comp = components.Get(component);
    NRadGame::CR14PlayerNavCS::MT * playercs = comp.holder.ComponentSystem<NRadGame::CR14PlayerNavCS>();
    return playercs->GrabOffset(comp.holder.Component(), arm);
}
}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14TouchInteractCS::LatestObjectToHandTransform(SCompactPoolHandle component, EArm arm) const {
    const SR14TouchInteractCI &comp = components.Get(component);
    RAD_ASSERT(comp.holder.Valid());
    const CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
    return playercs->LatestGrabbedObjectToHandTransform(comp.holder.Component(), arm);
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14TouchInteractCS::LatestAttachToHandWorld(SCompactPoolHandle component, EArm arm) const {
    const SR14TouchInteractCI &comp = components.Get(component);
    RAD_ASSERT(comp.holder.Valid());
    const CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
    return playercs->LatestGrabbedObjectAttachToHandWorld(comp.holder.Component(), arm);
}
}}

namespace NRadEngine { namespace NRadGame {
CQuaternion CR14TouchInteractCS::LatestAttachToHandWorldRotation(SCompactPoolHandle component, EArm arm) const {
    const SR14TouchInteractCI &comp = components.Get(component);
    RAD_ASSERT(comp.holder.Valid());
    const CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
    return playercs->LatestGrabbedObjectAttachToHandWorldRotation(comp.holder.Component(), arm);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::AddGrabOffset(SCompactPoolHandle component, SR14GrabOffset &offset) {
    SR14TouchInteractCI &comp = components.Get(component);
    CTransfQ &deltatransf = offset.transform;
    if (!CMath::FuzzyCmpEQ(deltatransf.R().Mag(), 1.0f, 4.76837158e-07f)) {
        RAD_ASSERT(false);
        deltatransf.R().Normalize();
    }
    RAD_ASSERT(Held(component));
    RAD_ASSERT(comp.holder.Valid());
    if (comp.holder.Valid()) {
        CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
        playercs->AddGrabOffset(comp.holder.Component(), offset);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractCS::AddGrabOffset() - 'Holder' was lost! Please let a programmer know, with any steps to reproduce."); } while (0);
    }
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::RemoveGrabOffset(SCompactPoolHandle component, SR14GrabOffset &offset) {
    SR14TouchInteractCI &comp = components.Get(component);
    RAD_ASSERT(comp.holder.Valid());
    if (comp.holder.Valid()) {
        CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
        playercs->RemoveGrabOffset(comp.holder.Component(), offset);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractCS::RemoveGrabOffset() - 'Holder' was lost! Please let a programmer know, with any steps to reproduce."); } while (0);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchInteractCS::RemoveAllGrabOffsets(SCompactPoolHandle hpool, EArm arm) {
    SR14TouchInteractCI &ci = components.Get(hpool);
    RAD_ASSERT(ci.holder.Valid());
    if (ci.holder.Valid()) {
        CR14PlayerNavCS::MT *playercs = ci.holder.ComponentSystem<CR14PlayerNavCS>();
        playercs->RemoveAllGrabOffsets(ci.holder.Component(), arm);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractCS::RemoveAllGrabOffsets() - 'Holder' was lost! Please let a programmer know, with any steps to reproduce."); } while (0);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::SetQueryDistance(SCompactPoolHandle h, float distance) {
    components.Get(h).querydistance = distance;
    AddRemoveToQueryTable(h, distance);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractCS::Translate(const C3Vector &offset) {
    for (unsigned short entryidx = 0; entryidx < components.numitems; entryidx++)
    {
        NRadGame::SR14TouchInteractCI &ci = components.entries[entryidx];
        ci.lastheldworldpos += offset;
    }
}
}}
