#include "game/r14/r14utils/sr14constraintutils.h"
#include "components/cphysicscs.h"
#include "game/cncagame.h"
#include "physics/cphbody.h"
#include "physics/cphgeo.h"
#include "physics/cphparticle.h"
#include "numerics/ctransf.h"
#include "components/ctransformcs.h"
#include "nodes/cnode3d.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include <math.h>
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine {
namespace NRadGame {
SR14ConstraintUtils::EAnchorBodyPart SR14ConstraintUtils::SPlayerData::CalculateAnchor(unsigned int prepass, unsigned int heldobjectscolliding)
{
    if (heldbodies[0] == heldbodies[1] && allowtwohandedgrab)
        return eBothArms;
    if (prepass || headcontested)
        return eHead;
    const unsigned int leftcanbeanchor = handflags[0].True(0x40);
    const unsigned int rightcanbeanchor = handflags[1].True(0x40);
    const unsigned int leftattached = handflags[0].True(1);
    const unsigned int rightattached = handflags[1].True(1);
    if (leftattached && rightattached) {
        const unsigned int leftmoveable = handflags[0].True(2);
        const unsigned int rightmoveable = handflags[1].True(2);
        if (!leftmoveable && rightmoveable && leftcanbeanchor)
            return eLeftArm;
        else if (!rightmoveable && leftmoveable && rightcanbeanchor)
            return eRightArm;
    }
    if (physicspriority[0] > physicspriority[1] && leftcanbeanchor)
        return eLeftArm;
    else if (physicspriority[0] < physicspriority[1] && rightcanbeanchor)
        return eRightArm;
    if (heldobjectscolliding)
        return eHead;
    if (maxlinkedpriority[0] > maxlinkedpriority[1] && leftcanbeanchor)
        return eLeftArm;
    else if (maxlinkedpriority[0] < maxlinkedpriority[1] && rightcanbeanchor)
        return eRightArm;
    const unsigned __int64 leftmovepri = attachedmoveablepriority[0];
    const unsigned __int64 rightmovepri = attachedmoveablepriority[1];
    if (attachedbodiesconnected && leftmovepri > rightmovepri && leftcanbeanchor)
        return eLeftArm;
    else if (attachedbodiesconnected && leftmovepri < rightmovepri && rightcanbeanchor)
        return eRightArm;
    const unsigned int leftcontested = handflags[0].True(4);
    const unsigned int rightcontested = handflags[1].True(4);
    if (leftcontested && !rightcontested && leftcanbeanchor)
        return eLeftArm;
    else if (rightcontested && !leftcontested && rightcanbeanchor)
        return eRightArm;
    if ((leftattached || rightattached) && handflags[mostrecentattached].True(0x40))
        return (EAnchorBodyPart)mostrecentattached;
    if (leftcontested && rightcontested) {
        if (firstcontestedframe[0] < firstcontestedframe[1] && leftcanbeanchor)
            return eLeftArm;
        else if (firstcontestedframe[1] < firstcontestedframe[0] && rightcanbeanchor)
            return eRightArm;
    }
    return eHead;
}
}
}

namespace NRadEngine { namespace NRadGame {
void SR14ConstraintUtils::SPlayerData::UpdateAnchor(unsigned int prepass, unsigned int heldobjectscolliding) { anchor = CalculateAnchor(prepass, heldobjectscolliding); }
}}

namespace NRadEngine { namespace NRadGame {
void SR14ConstraintUtils::SPlayerData::UpdateContested(EArm arm, unsigned int prepass, unsigned int newlycontested, const CncaGameSpace::MT *gamespace) {
    CFlagsT<unsigned int, 1> &flags = handflags[arm];
    if (prepass)
        return;
    const unsigned int contested = newlycontested || flags.True(4);
    flags.SetTo(4, contested);
    if (contested && flags.False(8))
        firstcontestedframe[arm] = gamespace->FrameNumber();
}
}}
namespace NRadEngine { namespace NRadGame {
CTransfQ SR14ConstraintUtils::CBodyLock::Frame(unsigned int updatemass) {
    if (rigidbody) {
        return rigidbody->dyntrans;
    } else if (body) {
        if (updatemass)
            body->UpdateCachedMassProperties(1, 1, 1);
        return CTransfQ(body->PosImmediate(), body->OrientImmediate());
    } else {
        RAD_ASSERT(false);
    }
    return CTransfQ();
}
}}
namespace NRadEngine { namespace NRadGame {
CTransfQ SR14ConstraintUtils::CBodyLock::Frame() const {
    if (rigidbody) {
        return rigidbody->dyntrans;
    } else if (body) {
        return CTransfQ(body->PosImmediate(), body->OrientImmediate());
    } else {
        RAD_ASSERT(false);
    }
    return CTransfQ();
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ SR14ConstraintUtils::ToParentFrame(const CTransfQ &frame, const CTransfQ &parentframe) { return CTransfQ::Combine(frame, parentframe.Inverse()); }
}}

namespace NRadEngine { namespace NRadGame {
float SR14ConstraintUtils::BodyToJointK(const CPhBody *b)
{
    if (!b || !b->Active() || b->EffectBody() || b->EarlyFailure())
        return 0.0f;
    return b->ExtConstraints() ? b->ExtConstraintsK() : 0.0f;
}
}}

namespace NRadEngine {
namespace NRadGame {
SR14ConstraintUtils::CBodyLock::CBodyLock(CR14GameplayConstraintSolver *solver_, CPhId id_) : solver(solver_), id(id_), nowifeelpad_(0), rigidbody(0), body(0)
{
    if (id != 0xffffffff) {
        solver->AcquireBody_(id, rigidbody, body);
        if (!rigidbody && !body)
            id = 0xffffffff;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
SR14ConstraintUtils::CBodyLock::~CBodyLock()
{
    if (id != 0xffffffff) {
        solver->ReleaseBody_(rigidbody, body);
        id = 0xffffffff;
    }
    solver = 0;
    rigidbody = 0;
    body = 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {

void SR14ConstraintUtils::ShapeMatch(const CTransfQ &dataworld, const CTransfQ &frame, CPhBody *b)
{
    C34Matrix mat;
    CTransfQ::CalcDelta(dataworld, frame).ToMatrix(mat);
    if (!b || b->EffectBody() || b->StaticMode() || b->EarlyFailure())
        return;
    if (b->Asleep())
        return;
    RAD_ASSERT(b->Asleep() == false);
    const SPhGeoFull &geof = b->Geo().Full();
    const unsigned __int64 bindcount = geof.particles.Used();
    C3Vector comexp(0.0f), newcom(0.0f);
    float sum = 0.0f;
    for (unsigned __int64 j = 0; j < bindcount; ++j) {
        const unsigned __int64 idx = j;
        float w = 1.0f;
        const C3Vector oldpos = geof.particles[idx].p;
        const C3Vector curpos = oldpos * mat;
        comexp += oldpos * w;
        newcom += curpos * w;
        sum += w;
    }
    const float isum = 1.0f / sum;
    comexp = comexp * isum * mat;
    newcom = newcom * isum;
    C34Matrix newmat = mat;
    newmat.Row3() += comexp - newcom;
    const float k = BodyToJointK(b);
    for (unsigned __int64 j = 0; j < bindcount; ++j) {
        const unsigned __int64 idx = j;
        float w = 1.0f;
        const C3Vector curpos = b->Particles()[idx].p;
        const C3Vector oldpos = geof.particles[idx].p;
        const C3Vector newpos = oldpos * newmat;
        const C3Vector delta = (newpos - curpos) * k;
        b->Particles()[j].p += delta * w;
    }
}
}
}

namespace NRadEngine {
void NRadGame::SR14ConstraintUtils::Project(const CTransfQ &frame, CPhBody *b) {
    if (!b || !b->data.geo.full) return;
    const auto &bind = b->data.geo.full->particles;
    const unsigned __int64 bindcount = bind.used;
    for (unsigned __int64 j = 0; j < bindcount; ++j)
        b->particles[j].p = bind.mem.ptr[j].p * frame;
}
}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CPhysicsCS> SR14ConstraintUtils::ParentPhysics(CComponentHandle<CTransformCS> &parenttransform) {
    CComponentHandle<CPhysicsCS> parentphysics;
    parentphysics.Find(parenttransform, kEmptySymbol);
    return parentphysics;
}
}}

namespace NRadEngine {
namespace NRadGame {
CTransfQ SR14ConstraintUtils::ParentFrame(const CBodyLock &parentbody, const CComponentHandle<CTransformCS> &transform,
                                          const CComponentHandle<CTransformCS> &parenttransform, const CNode3D *parentnode)
{
    CTransfQ frame;
    if (parentbody.Active() && parentbody.rigidbody) {
        frame = parentbody.rigidbody->dyntrans;
    } else if (parentbody.Active() && parentbody.body) {
        frame = CTransfQ(parentbody.body->PosImmediate(), parentbody.body->OrientImmediate());
    } else if (parenttransform.Valid()) {
        const CTransformCS *transformcs = parenttransform.ComponentSystem<CTransformCS>();
        const SCompactPoolHandle transformcomp = parenttransform.Component();
        frame = transformcs->ComputeLocalToWorldTransfQ(transformcomp);
    } else if (parentnode) {
        parentnode->ComputeLocalToWorld(frame);
    } else {
        const CTransformCS *transformcs = transform.ComponentSystem<CTransformCS>();
        frame = transformcs->ComputeParentToWorldTransfQ(transform.Component());
    }
    return frame;
}
}
}

namespace NRadEngine { namespace NRadGame {
CTransfQ SR14ConstraintUtils::ApplyDeltaFromLatestToAttach(const CTransfQ &realhandframe, const CTransfQ &attachhand, const CTransfQ &latesthand) {
    const CTransfQ realhandtolatesthand = CTransfQ::CalcLocal(latesthand, realhandframe);
    return CTransfQ::Combine(realhandtolatesthand, attachhand);
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int SR14ConstraintUtils::SetupGrabConstraint(unsigned int heldbyleft, unsigned int heldbyright, SGrabConstraintState &output, CR14GameplayConstraintSolver *solver,
                                                      CLocalComponentHandle<CR14TouchInteractCS> &ti, CBodyLock &grabbedbody, const CBodyLock &lefthand,
                                                      const CBodyLock &righthand, const SPlayerData &playerdata, unsigned int calchandtrans)
{
    const CR14TouchInteractCS::MT *tics = ti.ComponentSystem<CR14TouchInteractCS>();
    const SCompactPoolHandle tihandle = ti.Component();
    if (grabbedbody.Asleep()) {
        grabbedbody.WakeUp();
        return 0;
    }
    output.canmoveplayer = tics->CanMovePlayer(tihandle);
    output.overrideplayermassratio = tics->PlayerToObjectMassRatioOverride(tihandle);
    if (heldbyleft && heldbyright && playerdata.anchor == eBothArms)
        output.grabbingarm = eGrabConstraintBothArms;
    else if (heldbyleft && heldbyright)
        output.grabbingarm = tics->LastAttachedArm(tihandle) == NRadGame::eLeftArm ? eGrabConstraintLeftOnly : eGrabConstraintRightOnly;
    else if (heldbyleft)
        output.grabbingarm = eGrabConstraintLeftOnly;
    else if (heldbyright)
        output.grabbingarm = eGrabConstraintRightOnly;
    for (unsigned __int64 armi = 0; armi < 2; ++armi) {
        if (armi == 0 && !heldbyleft)
            continue;
        if (armi == 1 && !heldbyright)
            continue;
        const EArm arm = (EArm)armi;
        output.attachheldbodytohand[arm] = tics->AttachObjectToHandTransform(tihandle, arm);
        output.latestheldbodytohand[arm] = tics->LatestObjectToHandTransform(tihandle, arm);
        output.attachgraboffsetlocal[arm] = output.attachheldbodytohand[arm].Inverse().T();
        output.latestattachtohandworld[arm] = tics->LatestAttachToHandWorld(tihandle, arm);
        output.latestattachtohandworldr[arm] = tics->LatestAttachToHandWorldRotation(tihandle, arm);
        if (calchandtrans) {
            CTransfQ grabbedbodyframe;
            if (grabbedbody.Valid())
                grabbedbodyframe = grabbedbody.Frame(0);
            else
                grabbedbodyframe = tics->TransformWorldImmediate(tihandle);
            output.attachhandtrans[arm] = CTransfQ::Combine(output.attachheldbodytohand[arm].Inverse(), grabbedbodyframe);
            output.latesthandtrans[arm] = CTransfQ::Combine(output.latestheldbodytohand[arm].Inverse(), grabbedbodyframe);
            CBodyLock playerbody(solver, playerdata.headbody.Id());
            const C3Vector handpos = playerbody.Frame(0).T() - playerdata.handtoheadworldvr[arm].T();
            output.ghosthandxform[arm] = CTransfQ(handpos, playerdata.handori[arm]);
        } else {
            output.ghosthandxform[arm] = (arm == NRadGame::eLeftArm ? lefthand : righthand).Frame();
        }
    }
    return 1;
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector SR14ConstraintUtils::WorldGrabbedPos(CBodyLock &body, const CTransfQ &graboffsetlocal, unsigned int updatemass)
{
    CTransfQ grabposworld;
    if (body.rigidbody) {
        grabposworld = CTransfQ::Combine(graboffsetlocal, body.rigidbody->dyntrans);
    } else if (body.body) {
        if (updatemass)
            body.body->UpdateCachedMassProperties(1, 1, 1);
        CTransfQ localtoworld(body.body->PosImmediate(), body.body->OrientImmediate());
        grabposworld = CTransfQ::Combine(graboffsetlocal, localtoworld);
    } else {
        RAD_ASSERT(false);
    }
    return grabposworld.T();
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int SR14ConstraintUtils::SimpleContestedGrabTest(CBodyLock &body, const CTransfQ &graboffsetlocal, const C3Vector &lastgrabbedpos, float bounds) {
    if (!body.rigidbody && body.body)
        body.body->UpdateCachedMassProperties(1, 1, 1);
    const C3Vector grabbedposoninteract = WorldGrabbedPos(body, graboffsetlocal, 0);
    return (grabbedposoninteract - lastgrabbedpos).SquaredMag() > bounds * bounds;
}
}}

namespace NRadEngine { namespace NRadGame {
CPhId SR14ConstraintUtils::GrabbingHandBodyId(const SPlayerData &playerdata, EArm grabbingarm) { return playerdata.handbodies[grabbingarm].Id(); }
}}

namespace NRadEngine {
namespace NRadGame {
void SR14ConstraintUtils::ShockPropagation(CBodyLock &body, CBodyLock &parentbody, unsigned int &canmove, unsigned int &parentcanmove)
{
    if (body.Priority() == INFINITY)
        body.Shock(~0ull);
    if (parentbody.Priority() == INFINITY)
        parentbody.Shock(~0ull);
    if (body.ShockValue() && body.ShockValue() > parentbody.ShockValue())
        parentbody.Shock(body.ShockValue() - 1);
    if (parentbody.ShockValue() && parentbody.ShockValue() > body.ShockValue())
        body.Shock(parentbody.ShockValue() - 1);
    if (body.ShockValue() > parentbody.ShockValue() && parentcanmove)
        canmove = 0;
    else if (parentbody.ShockValue() > body.ShockValue() && canmove)
        parentcanmove = 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int SR14ConstraintUtils::SetupParentChildConstraint(CR14GameplayConstraintSolver *solver, CBodyLock &body, CBodyLock &parentbody, unsigned int &canmove,
                                                             unsigned int &parentcanmove, unsigned int knownviolated)
{
    if (!body.Valid())
        return 0;
    if (!body.Active())
        return 0;
    const unsigned int asleep = body.Asleep();
    const unsigned int parentasleep = parentbody.Asleep();
    if (!knownviolated && asleep && (!parentbody.Valid() || parentasleep))
        return 0;
    float pri = body.Priority();
    float ppri = parentbody.Priority();
    if (body.Warped() || parentbody.Warped())
        return 0;
    if (pri == ppri) {
        const SPlayerData &playerdata = solver->playerdata;
        const CPhId leftheldid = playerdata.heldbodies[0].Id();
        const CPhId rightheldid = playerdata.heldbodies[1].Id();
        const EArm hand = body.id == leftheldid ? NRadGame::eLeftArm : body.id == rightheldid ? NRadGame::eRightArm : eArmCount;
        const EArm parenthand = parentbody.id == leftheldid ? NRadGame::eLeftArm : parentbody.id == rightheldid ? NRadGame::eRightArm : eArmCount;
        if (hand != eArmCount && parenthand != eArmCount) {
            const unsigned __int64 movepri = playerdata.attachedmoveablepriority[hand];
            const unsigned __int64 parentmovepri = playerdata.attachedmoveablepriority[parenthand];
            if (movepri > parentmovepri)
                pri = INFINITY;
            else if (parentmovepri > movepri)
                ppri = INFINITY;
            else
                ppri = INFINITY;
        }
    }
    parentcanmove = parentbody.Active() && pri >= ppri && ppri != INFINITY ? 1 : 0;
    canmove = body.Active() && pri <= ppri ? 1 : 0;
    return 1;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQ SR14ConstraintUtils::ParentChildConstraintCalcLocal(const CComponentHandle<CTransformCS> &parent, const CComponentHandle<CTransformCS> &child,
                                                             const CNode3D *parentnode)
{
    if (parent.Valid()) {
        return CTransformCS::ComputeLocalTransform(parent, child);
    } else if (parentnode) {
        CTransfQ parentworld;
        parentnode->ComputeLocalToWorld(parentworld);
        CTransfQ childworld = child.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(child.Component());
        return CTransfQ::CalcLocal(parentworld, childworld);
    } else {
        return child.ComponentSystem<CTransformCS>()->LocalTransform(child.Component());
    }
}
}
}

namespace NRadEngine {
CTransfQ NRadGame::SR14ConstraintUtils::ParentChildConstraintParentToWorld(
    const CComponentHandle<CTransformCS> &parent, const CComponentHandle<CTransformCS> &child, const CNode3D *node) {
    if (parent.Valid()) return parent.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(parent.Component());
    if (node) {
        CTransfQ world;
        node->ComputeLocalToWorld(world);
        return world;
    }
    if (child.Valid()) return child.ComponentSystem<CTransformCS>()->ComputeParentToWorldTransfQ(child.Component());
    return CTransfQ();
}
}

namespace NRadEngine {
CPhId NRadGame::SR14ConstraintUtils::BodyId(const CComponentHandle<CPhysicsCS>& h)
{
    if (h.Valid()) {
        const CPhysicsCS::MT* phycs = h.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle phycomphandle = h.Component();
        CPhTarget bodytgt = phycs->PrimaryBody_(phycomphandle);
        return bodytgt.Id();
    }
    return CPhId(~0u);
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int SR14ConstraintUtils::SimpleContestedTest(CBodyLock &body, const C3Vector &lastpos, float tolerance)
{
    unsigned int contested = 0;
    if (!body.rigidbody && body.body)
        body.body->UpdateCachedMassProperties(1, 1, 1);
    const C3Vector pos = body.Frame(0).T();
    const C3Vector delta = pos - lastpos;
    contested = delta.SquaredMag() > tolerance * tolerance ? 1 : 0;
    return contested;
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int SR14ConstraintUtils::CBodyLock::Active() const {
    if (rigidbody)
        return rigidbody->active;
    else if (body)
        return body->Active();
    return 1;
}
unsigned int SR14ConstraintUtils::CBodyLock::Asleep() const {
    if (rigidbody)
        return rigidbody->asleep;
    else if (body)
        return body->Asleep();
    return 0;
}
unsigned int SR14ConstraintUtils::CBodyLock::Warped() const {
    if (rigidbody)
        return rigidbody->warped;
    else if (body)
        return body->Warped();
    return 0;
}
void SR14ConstraintUtils::CBodyLock::WakeUp() {
    if (rigidbody)
        rigidbody->deferwakeup = 1;
    else if (body)
        body->WakeUpDeferred();
}
float SR14ConstraintUtils::CBodyLock::Priority() const {
    if (rigidbody)
        return rigidbody->priority;
    else if (body)
        return body->Priority();
    return INFINITY;
}
unsigned __int64 SR14ConstraintUtils::CBodyLock::ShockValue() const {
    if (rigidbody) {
        return rigidbody->shock;
    } else if (body) {
        if (body->StaticMode() || body->Priority() == INFINITY)
            return ~0ull;
    } else {
        return ~0ull;
    }
    return 0;
}
void SR14ConstraintUtils::CBodyLock::Shock(unsigned __int64 value) {
    if (rigidbody)
        rigidbody->shock = CMath::Max(rigidbody->shock, value);
}
void SR14ConstraintUtils::CBodyLock::ResetShock() {
    if (rigidbody)
        rigidbody->shock = 0;
}
float SR14ConstraintUtils::CBodyLock::Mass() const {
    if (rigidbody)
        return rigidbody->mass;
    else if (body)
        return body->Mass();
    return INFINITY;
}
}}

namespace NRadEngine {
namespace NRadGame {
void SR14ConstraintUtils::CBodyLock::GoToDynamicFromFixed()
{
    if (!rigidbody && body && body->DynamicMode()) {
        body->GoToTimeT_(body->ItemZone().TimeRatioInv());
        body->UpdateCachedMassProperties(1, 1, 1);
        body->UpdateCachedOrientation();
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14ConstraintUtils::CBodyLock::GoToFixedFromDynamic()
{
    if (!rigidbody && body && body->DynamicMode())
        body->GoToTimeT_(body->ItemZone().TimeRatio());
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14ConstraintUtils::SetupResolutionJoint(CPhJoint::SResolutionJoint &joint, const CBodyLock &lock)
{
    if (lock.rigidbody) {
        joint.mass = lock.rigidbody->mass;
        joint.imass = lock.rigidbody->imass;
        joint.com = lock.rigidbody->com;
        joint.it = C33lMatrix(lock.rigidbody->it);
        joint.iit = C33lMatrix(lock.rigidbody->iit);
    } else if (lock.body) {
        RAD_ASSERT(lock.body != nullptr);
        joint.mass = lock.body->Mass();
        joint.imass = lock.body->InverseMass();
        joint.com = lock.body->COMImmediate();
        joint.it = C33lMatrix(lock.body->InertiaTensor());
        joint.iit = C33lMatrix(lock.body->InverseInertiaTensor());
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector SR14ConstraintUtils::ClosingImpulse(C3Vector pos, C3Vector offset, const CBodyLock &body)
{
    C3Vector imp(0.0f);
    if (body.rigidbody)
        imp = CGeoMath::ClosingImpulse<C33Matrix, float>(pos, offset, body.rigidbody->dyntrans.T(), body.rigidbody->imass, body.rigidbody->iit);
    else if (body.body)
        imp = CGeoMath::ClosingImpulse<C33Matrix, float>(pos, offset, body.body->COMImmediate(), body.body->InverseMass(), body.body->InverseInertiaTensor());
    else
        RAD_ASSERT(false);
    return imp;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14ConstraintUtils::CBodyLock::Project(const CTransfQ &frame)
{
    const float tsqchange = (Frame(0).T() - frame.T()).SquaredMag();
    const float rsqchange = (Frame(0).R() - frame.R()).SquaredMag();
    if (tsqchange > 0.001f * 0.001f || rsqchange > 0.001f * 0.001f)
        WakeUp();
    if (rigidbody) {
        const CQuaternion rot = frame.R() * rigidbody->dyntrans.R().Conjugate();
        C33Matrix rotmat;
        ToRotation_(rot, rotmat);
        const C33Matrix trans = rotmat.Transpose();
        rigidbody->it = trans * rigidbody->it * rotmat;
        rigidbody->iit = trans * rigidbody->iit * rotmat;
        rigidbody->dyntrans = frame;
        rigidbody->dyntrans.R().Normalize();
        rigidbody->com = rigidbody->dyntrans.T() + rigidbody->comoffset * rigidbody->dyntrans.R();
        rigidbody->dirty = 1;
    } else {
        SR14ConstraintUtils::Project(frame, body);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14GameplayConstraintSolver &SR14ConstraintUtils::GetSolverST(CncaGameSpace::MT *gs) {
    CR14GameplayConstraintSolver &solver = static_cast<CR14Game *>(gs->GetST()->Game())->GameplayConstraintSolver();
    return solver;
}
}}
