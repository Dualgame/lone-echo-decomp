#pragma once

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cgraph.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "game/r14/r14game/cr14furyphzone.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SPhCustomConstraintEventRecord; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { namespace NRadGame {
class CR14GameplayConstraintSolver {
public:
    struct MT;
    struct SLastPlayerFuryImpact;
    struct SBodyRelationship;
    struct SConstraintGraph;
    struct SIslandRange;
    struct SActiveRigidBody;
    struct SProjectionContext;
    struct SR14Constraint;
    ::NRadEngine::CSpinLockPtr spinlock;
    ::NRadEngine::CMap<unsigned __int64,::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint> constraints;
    unsigned __int64 nextconstraintid;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext> contextsbyisland;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody> activerigidbodies;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange> islandranges;
    struct SConstraintGraph {
    public:
        struct SLinkHandle;
        struct SEdge;
        struct SVertex;
        ::NRadEngine::CGraphT<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex,::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge> graph;
        ::NRadEngine::CMap<::NRadEngine::CPhId,unsigned int> vertexhandles;
        void Initialize(::NRadEngine::CAllocator *, unsigned int, unsigned int);
        unsigned int Contains(::NRadEngine::CPhId);
        unsigned int Contains(::NRadEngine::CPhId, unsigned int &);
        unsigned int Add(::NRadEngine::CPhId);
        ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle Link(::NRadEngine::CPhId, ::NRadEngine::CPhId, unsigned __int64, ::NRadEngine::SCompactPoolHandle);
        void Unlink(::NRadEngine::CPhId, ::NRadEngine::CPhId, const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle &);
        unsigned int RemoveVertexIfOrphaned(unsigned int);
        float MaxConnectedPriority(::NRadEngine::CPhZone *, ::NRadEngine::CPhId, ::NRadEngine::CPhId);
        unsigned int Connected(::NRadEngine::CPhId, ::NRadEngine::CPhId, ::NRadEngine::CPhId);
        void WakeConnectedBodies(::NRadEngine::CPhZone *, ::NRadEngine::CPhId);
        void RecoverableExcludeConnectedBodies(::NRadEngine::CPhZone *, ::NRadEngine::CPhId, ::NRadEngine::CPhTarget);
        void RecursiveTeleport(::NRadEngine::CPhZone *, ::NRadEngine::CPhTarget, const ::NRadEngine::CTransfQ &, ::NRadEngine::CPhTarget);
        void PrepareConstraintIslands(::NRadEngine::CPhZone *, const ::NRadEngine::CMap<unsigned __int64,::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint> &, const ::NRadEngine::CMap<::NRadEngine::CPhId,::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody> &, ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext> &, ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange> &, ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody> &);
    };
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph constraintgraph;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship> bodyrelationships;
    ::NRadEngine::CMap<::NRadEngine::CPhId,::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody> rigidbodies;
    ::NRadEngine::CPhZone * zone;
    unsigned __int64 postintegrationconstraintid;
    unsigned __int64 furycollisiondiscoverconstraintsid;
    unsigned __int64 furycollisioncollisioniterationsid;
    unsigned __int64 furycollisionsecondarycollisionresolutionid;
    unsigned __int64 furycollisionprocesscontactsid;
    unsigned __int64 duringphysicsconstraintid;
    ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData playerdata;
    static void UpdateRigidBody(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody &, ::NRadEngine::CPhBody &, float, unsigned int);
    static void ProjectRigidBody(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody &, ::NRadEngine::CPhBody &, float);
    ::NRadEngine::NRadGame::CR14FuryPhZone furyzone;
    ::NRadEngine::CPhTarget newclosestfurytgt;
    ::NRadEngine::CPhId furycollisionplayerid;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CPhTarget furycollisionfurytgt;
    struct SLastPlayerFuryImpact {
    public:
        unsigned __int64 frame;
        ::NRadEngine::CPhTarget body0;
        ::NRadEngine::CPhTarget body1;
        ::NRadEngine::C3Vector nrm;
        ::NRadEngine::C3Vector poc;
    };
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact lastplayerfuryimpact;
protected:
    void UpdateRigidBodies(unsigned int);
    void ProjectRigidBodies();
    ::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody * GetRigidBody(::NRadEngine::CPhId);
    void RemoveRigidBody(::NRadEngine::CPhId);
    unsigned int BodyRelationshipRangeForConstraint(unsigned __int64, unsigned __int64 &, unsigned __int64 &);
public:
    CR14GameplayConstraintSolver();
    int Initialize(::NRadEngine::CPhZone *);
    int Shutdown();
    unsigned int PostIntegrationPreSolverStep(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    unsigned int FuryCollisionDiscoverConstraints(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    unsigned int FuryCollisionCollisionIterations(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    unsigned int DuringPhysicsSolverConstraint(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    unsigned int FuryCollisionSecondaryCollisionResolution(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    unsigned int FuryCollisionProcessContacts(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    void AcquireBody_(::NRadEngine::CPhId, ::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody * &, ::NRadEngine::CPhBody * &);
    void ReleaseBody_(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody *, ::NRadEngine::CPhBody *);
    unsigned __int64 RegisterConstraint(void *, void (*)(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &));
    void UnregisterConstraint(unsigned __int64);
    void UnregisterPlayerConstraints();
    void RegisterConstraintBodyPair(unsigned __int64, const ::NRadEngine::CPair<::NRadEngine::CPhTarget,::NRadEngine::CPhTarget> &, ::NRadEngine::SCompactPoolHandle);
    void UnregisterConstraintBodyPair(unsigned __int64, const ::NRadEngine::CPair<::NRadEngine::CPhTarget,::NRadEngine::CPhTarget> &, ::NRadEngine::SCompactPoolHandle);
    void RegisterConstraintBodyHand(unsigned __int64, ::NRadEngine::CPhTarget, ::NRadEngine::NRadGame::EArm, ::NRadEngine::SCompactPoolHandle);
    void UnregisterConstraintBodyHand(unsigned __int64, ::NRadEngine::CPhTarget, ::NRadEngine::NRadGame::EArm, ::NRadEngine::SCompactPoolHandle);
    void RegisterConstraintHandHead(unsigned __int64, ::NRadEngine::NRadGame::EArm, ::NRadEngine::SCompactPoolHandle);
    void UnregisterConstraintHandHead(unsigned __int64, ::NRadEngine::NRadGame::EArm, ::NRadEngine::SCompactPoolHandle);
    unsigned int AddBody(::NRadEngine::CPhId, unsigned int);
    void RemoveBodyIfOrphaned(::NRadEngine::CPhId);
    void RemoveBody(::NRadEngine::CPhId);
    void AddBodyRelationship(unsigned __int64, ::NRadEngine::CPhId, ::NRadEngine::CPhId, ::NRadEngine::SCompactPoolHandle);
    void InvalidateBodyRelationship(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &);
    unsigned int IsConstrained(::NRadEngine::CPhTarget);
    void RecursiveTeleport(::NRadEngine::CPhTarget, const ::NRadEngine::CTransfQ &);
    void SetClosestFury(::NRadEngine::CPhTarget);
    const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact & LastPlayerFuryImpact();
    ::NRadEngine::NRadGame::SR14ConstraintUtils::EAnchorBodyPart AnchorBodyPart();
    unsigned int AnchorContested();
    float MaxConnectedPriority(::NRadEngine::CPhId);
    unsigned int Connected(::NRadEngine::CPhId, ::NRadEngine::CPhId);
    const ::NRadEngine::CPhZone & Zone();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver) == 2104, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, spinlock) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::spinlock");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, constraints) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::constraints");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, nextconstraintid) == 80, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::nextconstraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, contextsbyisland) == 88, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::contextsbyisland");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, activerigidbodies) == 144, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::activerigidbodies");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, islandranges) == 200, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::islandranges");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, constraintgraph) == 256, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::constraintgraph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, bodyrelationships) == 744, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::bodyrelationships");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, rigidbodies) == 800, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::rigidbodies");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, zone) == 864, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::zone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, postintegrationconstraintid) == 872, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::postintegrationconstraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisiondiscoverconstraintsid) == 880, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisiondiscoverconstraintsid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisioncollisioniterationsid) == 888, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisioncollisioniterationsid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisionsecondarycollisionresolutionid) == 896, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisionsecondarycollisionresolutionid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisionprocesscontactsid) == 904, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisionprocesscontactsid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, duringphysicsconstraintid) == 912, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::duringphysicsconstraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, playerdata) == 920, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::playerdata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furyzone) == 1264, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furyzone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, newclosestfurytgt) == 1968, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::newclosestfurytgt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisionplayerid) == 1992, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisionplayerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, pad_) == 1996, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, furycollisionfurytgt) == 2000, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::furycollisionfurytgt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver, lastplayerfuryimpact) == 2024, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::lastplayerfuryimpact");
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact) == 80, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact, frame) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact::frame");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact, body0) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact::body0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact, body1) == 32, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact::body1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact, nrm) == 56, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact::nrm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact, poc) == 68, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SLastPlayerFuryImpact::poc");
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph) == 488, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph, graph) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::graph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph, vertexhandles) == 424, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::vertexhandles");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint {
public:
    void *data;
    void (* method)(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint) == 16, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint, data) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint, method) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint::method");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext {
public:
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SR14Constraint * constraint;
    ::NRadEngine::SCompactPoolHandle constrainthandle;
    ::NRadEngine::CPhId body1;
    ::NRadEngine::CPhId body2;
    ::NRadEngine::SPad<4> pad_;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext) == 24, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext, constraint) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext::constraint");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext, constrainthandle) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext::constrainthandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext, body1) == 12, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext::body1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext, body2) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext::body2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SProjectionContext::pad_");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody {
public:
    ::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody * rigidbody;
    ::NRadEngine::CPhBody * body;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody) == 16, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody, rigidbody) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody::rigidbody");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody, body) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody::body");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange {
public:
    unsigned int firstidx;
    unsigned int lastidx;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange) == 8, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange, firstidx) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange::firstidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange, lastidx) == 4, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SIslandRange::lastidx");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex : public ::NRadEngine::CVertex {
public:
    ::NRadEngine::CPhId body;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex) == 20, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex, body) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SVertex::body");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge : public ::NRadEngine::CEdge {
public:
    unsigned __int64 constraintid;
    ::NRadEngine::SCompactPoolHandle constrainthandle;
    ::NRadEngine::SPad<4> pad_;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge) == 24, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge, constraintid) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge, constrainthandle) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge::constrainthandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SEdge::pad_");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle {
public:
    unsigned int body1verth;
    unsigned int body2verth;
    unsigned int body1sedgeh;
    unsigned int body1tedgeh;
    unsigned int body2sedgeh;
    unsigned int body2tedgeh;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle) == 24, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body1verth) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body1verth");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body2verth) == 4, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body2verth");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body1sedgeh) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body1sedgeh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body1tedgeh) == 12, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body1tedgeh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body2sedgeh) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body2sedgeh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle, body2tedgeh) == 20, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle::body2tedgeh");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship {
public:
    unsigned __int64 constraintid;
    ::NRadEngine::SCompactPoolHandle constrainthandle;
    ::NRadEngine::CPhId body1;
    ::NRadEngine::CPhId body2;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle linkhandle;
    static __int64 Compare(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &, const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &);
    unsigned int operator==(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
    unsigned int operator!=(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
    unsigned int operator>(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
    unsigned int operator>=(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
    unsigned int operator<(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
    unsigned int operator<=(const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &) const;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship) == 48, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, constraintid) == 0, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, constrainthandle) == 8, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::constrainthandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, body1) == 12, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::body1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, body2) == 16, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::body2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship, linkhandle) == 24, "offsetof NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::linkhandle");
struct NRadEngine::NRadGame::CR14GameplayConstraintSolver::MT : public ::NRadEngine::NRadGame::CR14GameplayConstraintSolver {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameplayConstraintSolver::MT) == 2104, "sizeof NRadEngine::NRadGame::CR14GameplayConstraintSolver::MT");

inline ::NRadEngine::NRadGame::SR14ConstraintUtils::EAnchorBodyPart NRadEngine::NRadGame::CR14GameplayConstraintSolver::AnchorBodyPart() { return playerdata.anchor; }

inline unsigned int NRadEngine::NRadGame::CR14GameplayConstraintSolver::AnchorContested() {
    if (playerdata.anchor == SR14ConstraintUtils::eHead)
        return playerdata.headcontested;
    else if (playerdata.anchor == SR14ConstraintUtils::eBothArms)
        return playerdata.handflags[0].True(4) || playerdata.handflags[1].True(4);
    else
        return playerdata.handflags[playerdata.anchor].True(4);
}
inline unsigned int NRadEngine::NRadGame::CR14GameplayConstraintSolver::Connected(::NRadEngine::CPhId a, ::NRadEngine::CPhId b) { return constraintgraph.Connected(a, b, playerdata.headbody.Id()); }
inline float NRadEngine::NRadGame::CR14GameplayConstraintSolver::MaxConnectedPriority(::NRadEngine::CPhId id) { return constraintgraph.MaxConnectedPriority(zone, id, playerdata.headbody.Id()); }

inline __int64 NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::Compare(const SBodyRelationship &l, const SBodyRelationship &r) {
    return l.constraintid < r.constraintid ? -1 : l.constraintid > r.constraintid ? 1 : 0;
}
inline unsigned int NRadEngine::NRadGame::CR14GameplayConstraintSolver::SBodyRelationship::operator>(const SBodyRelationship &r) const { return Compare(*this, r) > 0; }
namespace NRadEngine {
inline unsigned int BinarySearch(NRadGame::CR14GameplayConstraintSolver::SBodyRelationship *const &items, unsigned __int64 count,
                                 const NRadGame::CR14GameplayConstraintSolver::SBodyRelationship &key, unsigned __int64 &index) {
    typedef NRadGame::CR14GameplayConstraintSolver::SBodyRelationship T;
    return BinarySearch(items, count, key, index, [](T &l, const T &k) { return CompareSimpleTypes<T, T>::Compare(l, k); });
}
}

inline const ::NRadEngine::CPhZone & NRadEngine::NRadGame::CR14GameplayConstraintSolver::Zone() { return *zone; }
