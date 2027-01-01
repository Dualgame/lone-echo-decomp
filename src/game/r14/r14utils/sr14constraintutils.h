#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphjoint.h"
#include "game/r14/r14components/r14playershareddata.h"
#include <stddef.h>
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame { class CR14GameplayConstraintSolver; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame {
struct SR14ConstraintUtils {
    enum EAnchorBodyPart : unsigned int { eLeftArm = 0, eRightArm = 1, eHead = 2, eBothArms = 3 };
    static float BodyToJointK(const ::NRadEngine::CPhBody *);
    static ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> ParentPhysics(::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &);
    static ::NRadEngine::CTransfQ ApplyDeltaFromLatestToAttach(const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &);
    enum EGrabConstraintGrabType : int { eGrabConstraintLeftOnly = 0, eGrabConstraintRightOnly = 1, eGrabConstraintBothArms = 2 };
    struct SGrabConstraintState;
    struct SConstraintProjectionContext;
    class CBodyLock;
    struct SRigidBody;
    struct SPlayerData;
    static unsigned int SetupGrabConstraint(unsigned int, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::CR14GameplayConstraintSolver *, ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int);
    static ::NRadEngine::C3Vector WorldGrabbedPos(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::CTransfQ &, unsigned int);
    static unsigned int SimpleContestedGrabTest(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::CTransfQ &, const ::NRadEngine::C3Vector &, float);
    static ::NRadEngine::CPhId BodyId(const ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> &);
    static ::NRadEngine::CPhId BodyId(const ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &);
    static ::NRadEngine::CPhId GrabbingHandBodyId(const ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, ::NRadEngine::NRadGame::EArm);
    static void ShockPropagation(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, unsigned int &, unsigned int &);
    static unsigned int SetupParentChildConstraint(::NRadEngine::NRadGame::CR14GameplayConstraintSolver *, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, unsigned int &, unsigned int &, unsigned int);
    static ::NRadEngine::CTransfQ ParentChildConstraintCalcLocal(const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ParentChildConstraintParentToWorld(const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CNode3D *);
    static unsigned int SimpleContestedTest(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::C3Vector &, float);
    static ::NRadEngine::CTransfQ ParentFrame(const ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ToParentFrame(const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &);
    static void SetupResolutionJoint(::NRadEngine::CPhJoint::SResolutionJoint &, const ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
    static ::NRadEngine::C3Vector ClosingImpulse(::NRadEngine::C3Vector, ::NRadEngine::C3Vector, const ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
    static void ShapeMatch(const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &, ::NRadEngine::CPhBody *);
    static void Project(const ::NRadEngine::CTransfQ &, ::NRadEngine::CPhBody *);
    static ::NRadEngine::NRadGame::CR14GameplayConstraintSolver & GetSolverST(::NRadEngine::CncaGameSpace::MT *);
    template <class T0> static ::NRadEngine::CPair<::NRadEngine::CPhTarget,::NRadEngine::CPhTarget> ParentChildConstraintBodyPair(const T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils) == 1, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils");
struct NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData {
public:
    ::NRadEngine::CPhTarget handbodies[2];
    ::NRadEngine::CPhTarget heldbodies[2];
    ::NRadEngine::CPhTarget palmbodies[2];
    ::NRadEngine::CQuaternion handori[2];
    float physicspriority[2];
    float maxlinkedpriority[2];
    unsigned __int64 attachedmoveablepriority[2];
    ::NRadEngine::CFlagsT<unsigned int,1> handflags[2];
    unsigned __int64 firstcontestedframe[2];
    ::NRadEngine::CTransfQ handtoheadworldvr[2];
    ::NRadEngine::CPhTarget headbody;
    ::NRadEngine::NRadGame::EArm mostrecentattached;
    unsigned int attachedbodiesconnected;
    unsigned int headcontested;
    ::NRadEngine::NRadGame::SR14ConstraintUtils::EAnchorBodyPart anchor;
    unsigned int allowtwohandedgrab;
    float mass;
    ::NRadEngine::NRadGame::SR14ConstraintUtils::EAnchorBodyPart CalculateAnchor(unsigned int, unsigned int);
    void UpdateAnchor(unsigned int, unsigned int);
    void UpdateContested(::NRadEngine::NRadGame::EArm, unsigned int, unsigned int, const ::NRadEngine::CncaGameSpace::MT *);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData) == 344, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, handbodies) == 0, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::handbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, heldbodies) == 48, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::heldbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, palmbodies) == 96, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::palmbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, handori) == 144, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::handori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, physicspriority) == 176, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::physicspriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, maxlinkedpriority) == 184, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::maxlinkedpriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, attachedmoveablepriority) == 192, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::attachedmoveablepriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, handflags) == 208, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::handflags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, firstcontestedframe) == 216, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::firstcontestedframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, handtoheadworldvr) == 232, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::handtoheadworldvr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, headbody) == 296, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::headbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, mostrecentattached) == 320, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::mostrecentattached");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, attachedbodiesconnected) == 324, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::attachedbodiesconnected");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, headcontested) == 328, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::headcontested");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, anchor) == 332, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::anchor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, allowtwohandedgrab) == 336, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::allowtwohandedgrab");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData, mass) == 340, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData::mass");
struct NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody {
public:
    ::NRadEngine::CTransfQ dyntrans;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::C3Vector comoffset;
    float mass;
    float imass;
    ::NRadEngine::C33Matrix it;
    ::NRadEngine::C33Matrix iit;
    unsigned int active;
    unsigned int asleep;
    unsigned int warped;
    unsigned int deferwakeup;
    float priority;
    unsigned int dirty;
    unsigned int destroywhenorphaned;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 shock;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody) == 176, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, dyntrans) == 0, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::dyntrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, com) == 32, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::com");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, comoffset) == 44, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::comoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, mass) == 56, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::mass");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, imass) == 60, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::imass");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, it) == 64, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::it");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, iit) == 100, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::iit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, active) == 136, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::active");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, asleep) == 140, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::asleep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, warped) == 144, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::warped");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, deferwakeup) == 148, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::deferwakeup");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, priority) == 152, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::priority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, dirty) == 156, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::dirty");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, destroywhenorphaned) == 160, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::destroywhenorphaned");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, pad_) == 164, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody, shock) == 168, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody::shock");
class NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock {
public:
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver * solver;
    ::NRadEngine::CPhId id;
    ::NRadEngine::SPad<4> nowifeelpad_;
    ::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody * rigidbody;
    ::NRadEngine::CPhBody * body;
    CBodyLock(::NRadEngine::NRadGame::CR14GameplayConstraintSolver *, ::NRadEngine::CPhId);
    ~CBodyLock();
    unsigned int Valid();
    unsigned int Active() const;
    unsigned int Asleep() const;
    unsigned int Warped() const;
    void WakeUp();
    float Priority() const;
    unsigned __int64 ShockValue() const;
    void Shock(unsigned __int64);
    void ResetShock();
    float Mass() const;
    void GoToDynamicFromFixed();
    void GoToFixedFromDynamic();
    ::NRadEngine::CTransfQ Frame(unsigned int);
    ::NRadEngine::CTransfQ Frame() const;
    void Project(const ::NRadEngine::CTransfQ &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock) == 32, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock, solver) == 0, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::solver");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock, id) == 8, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::id");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock, nowifeelpad_) == 12, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::nowifeelpad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock, rigidbody) == 16, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::rigidbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock, body) == 24, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::body");
struct NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext {
public:
    void *context;
    ::NRadEngine::SCompactPoolHandle handle;
    ::NRadEngine::CPhId body1;
    ::NRadEngine::CPhId body2;
    unsigned int prepass;
    unsigned __int64 iter;
    unsigned __int64 itercount;
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver * solver;
    ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData * playerdata;
    unsigned int shock;
    ::NRadEngine::SPad<4> pad3_;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext) == 64, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, context) == 0, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::context");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, handle) == 8, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::handle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, body1) == 12, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::body1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, body2) == 16, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::body2");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, prepass) == 20, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::prepass");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, iter) == 24, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::iter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, itercount) == 32, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::itercount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, solver) == 40, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::solver");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, playerdata) == 48, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::playerdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, shock) == 56, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::shock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext, pad3_) == 60, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext::pad3_");
struct NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState {
public:
    ::NRadEngine::NRadGame::SR14ConstraintUtils::EGrabConstraintGrabType grabbingarm;
    unsigned int canmoveplayer;
    unsigned int canmoveobject;
    ::NRadEngine::SPad<4> pad_;
    float overrideplayermassratio;
    ::NRadEngine::CTransfQ ghosthandxform[2];
    ::NRadEngine::C3Vector attachgraboffsetlocal[2];
    ::NRadEngine::CTransfQ attachheldbodytohand[2];
    ::NRadEngine::CTransfQ latestheldbodytohand[2];
    ::NRadEngine::CTransfQ attachhandtrans[2];
    ::NRadEngine::CTransfQ latesthandtrans[2];
    ::NRadEngine::C3Vector latestattachtohandworld[2];
    ::NRadEngine::CQuaternion latestattachtohandworldr[2];
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState) == 420, "sizeof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, grabbingarm) == 0, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::grabbingarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, canmoveplayer) == 4, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::canmoveplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, canmoveobject) == 8, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::canmoveobject");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, overrideplayermassratio) == 16, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::overrideplayermassratio");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, ghosthandxform) == 20, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::ghosthandxform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, attachgraboffsetlocal) == 84, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::attachgraboffsetlocal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, attachheldbodytohand) == 108, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::attachheldbodytohand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, latestheldbodytohand) == 172, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::latestheldbodytohand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, attachhandtrans) == 236, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::attachhandtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, latesthandtrans) == 300, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::latesthandtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, latestattachtohandworld) == 364, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::latestattachtohandworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState, latestattachtohandworldr) == 388, "offsetof NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState::latestattachtohandworldr");

inline unsigned int NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock::Valid() { return id != 0xffffffff; }

#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphid.h"
namespace NRadEngine { namespace NRadGame {
template <class T0> CPair<CPhTarget, CPhTarget> SR14ConstraintUtils::ParentChildConstraintBodyPair(const T0 &ci) {
    CPhTarget child = ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.physics.Component());
    RAD_ASSERT(child.HasTarget());
    CPhTarget parent;
    if (ci.parentphysics.Valid())
        parent = ci.parentphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.parentphysics.Component());
    return CPair<CPhTarget, CPhTarget>(child, parent);
}
}}
