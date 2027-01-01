#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14GrabOffset; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractQuery; }}
namespace NRadEngine { class C3Vector; }
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { struct SPlayerState; }}
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { struct SGrabAttachInfo; }}
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { namespace NRadGame { enum EGrabTarget : unsigned int; } }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { namespace NRadGame { class CR14LevelTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame {
class CR14HandController {
public:
    struct SArmRayCollection;
    struct STouchRayCastTask;
    struct SPalmPropBodyQuery;
    struct SArmRayCollection {
    public:
        unsigned int bestgrabidx;
        unsigned int bestdangeridx;
        ::NRadEngine::CRay rays[8];
        ::NRadEngine::NRadGame::SMeshHit hits[9];
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> rayhitobjects[9];
    };
    ::NRadEngine::NRadGame::CR14HandController::SArmRayCollection armrays[2];
    ::NRadEngine::NRadGame::SGrabAttachInfo bestgrabcandidate[2];
    ::NRadEngine::NRadGame::SGrabAttachInfo bestdangercandidate[2];
    ::NRadEngine::CFlagsT<unsigned int,1> armflags[2];
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger danger[2];
    ::NRadEngine::NRadGame::SGrabAttachInfo heldtouchcandidate[2];
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> heldobjects[2];
    ::NRadEngine::CPhTarget prevheldbody[2];
    unsigned int prevheldcanmove[2];
    ::NRadEngine::C3Vector handposondetach[2];
    ::NRadEngine::C3Vector handgraboffsetlocalondetach[2];
    float timesincedetach[2];
    float pregrabtimer[2];
    float pregrabmaxtime[2];
    float grabradiusscale[2];
    ::NRadEngine::C3Vector prevattachpt[2];
    ::NRadEngine::C3Vector prevattachnml[2];
    ::NRadEngine::C3Vector curattachpt[2];
    ::NRadEngine::C3Vector curattachnml[2];
    ::NRadEngine::CPhSamplePoint attachphsamplept[2];
    ::NRadEngine::CTransfQ desiredobjecttohand[2];
    ::NRadEngine::CTransfQ attachobjecttohand[2];
    ::NRadEngine::CTransfQ latestobjecttohand[2];
    ::NRadEngine::C3Vector latestattachtohandworld[2];
    ::NRadEngine::CQuaternion latestattachtohandworldr[2];
    ::NRadEngine::CSimpleMap<unsigned int,::NRadEngine::NRadGame::SR14GrabOffset> offsetmap[2];
    unsigned int currentgraboffsetid[2];
    ::NRadEngine::CSpinLockPtr graboffsetlock[2];
    unsigned int idcounter;
    ::NRadEngine::SPad<4> grabpad_;
    ::NRadEngine::NRadGame::CR14TouchInteractQuery * query;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> sweeppattern;
    ::NRadEngine::NRadGame::SPlayerState playerstate;
    ::NRadEngine::CncaGameSpace::MT * gamespace;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask> tasks;
    unsigned __int64 teleportobjframe;
    ::NRadEngine::C3Vector teleportobjvel;
    ::NRadEngine::SPad<4> telepad_;
protected:
    void UpdateQueryBodiesNearHands(const ::NRadEngine::NRadGame::SPlayerState &);
    void UpdateMeshHitsCast(const ::NRadEngine::NRadGame::SPlayerState &, ::NRadEngine::TTaskGroup *, ::NRadEngine::CPhId);
    void UpdateMeshHitsCollate(const ::NRadEngine::NRadGame::SPlayerState &);
    void UpdateAttachedObjectsBeforePhysics(const ::NRadEngine::NRadGame::SPlayerState &, float);
    void UpdateAttachedObjectsAfterPhysics();
    unsigned int FindHoldableObjectNoVR(::NRadEngine::NRadGame::SGrabAttachInfo &, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::NRadGame::SPlayerState &, ::NRadEngine::NRadGame::EGrabTarget, ::NRadEngine::CPhId);
    void ReleaseHeldObject(::NRadEngine::NRadGame::EArm, unsigned int);
    unsigned int CanHoldAtSameTime(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS>, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS>, unsigned int &);
    unsigned int CanHoldAtSameTime(::NRadEngine::CPhTarget, unsigned int, ::NRadEngine::CPhTarget, unsigned int, unsigned int &);
    void InitializeArmSweepRayPattern();
    void InitializeRayCollection();
    void ReleaseObjectInGS(::NRadEngine::CncaGameSpace *);
    void UpdatePreGrabSettings(float, unsigned int);
public:
    int Initialize(::NRadEngine::CncaGameSpace::MT *);
    int Shutdown();
    void UpdateBeginFrame();
    void UpdateBeforePhysicsBeforeRaycasts(const ::NRadEngine::NRadGame::SPlayerState &, float, ::NRadEngine::TTaskGroup *);
    void UpdateBeforePhysicsAfterRaycasts(const ::NRadEngine::NRadGame::SPlayerState &, float);
    void UpdateAfterPhysics();
    void UpdateGrabOffsets(float);
    void OnGamespaceUnload(::NRadEngine::CncaGameSpace *);
    void OnGamespaceDisabled(::NRadEngine::CncaGameSpace *);
    void UpdateHoldableAttach(::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::SGrabAttachInfo &);
    void AttachToHoldable(::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::SGrabAttachInfo &, unsigned int, unsigned int);
    void ForceReleaseHeldObjects(unsigned int);
    void ForceReleaseHeldObject(::NRadEngine::NRadGame::EArm, unsigned int, unsigned int);
    void RefreshGrab(::NRadEngine::NRadGame::EArm);
    unsigned int ForceGrab(::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhId, unsigned int);
    unsigned int ForceGrab(::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::EGrabTarget, unsigned int);
    void EnableGrab(::NRadEngine::NRadGame::EArm, unsigned int);
    void DisableGripBreakUntilRelease(::NRadEngine::NRadGame::EArm);
    unsigned int IsHoldingObject() const;
    unsigned int IsHoldingObject(::NRadEngine::NRadGame::EArm) const;
    unsigned int IsHoldingMoveableObject(::NRadEngine::NRadGame::EArm) const;
    unsigned int IsHoldingStaticObject() const;
    unsigned int IsHoldingStaticObject(::NRadEngine::NRadGame::EArm) const;
    unsigned int IsHoldingBody(::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhId) const;
    unsigned int AttachedThisFrame(::NRadEngine::NRadGame::EArm) const;
    unsigned __int64 MoveablePriority(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector PrevAttachPoint(::NRadEngine::NRadGame::EArm) const;
    float TimeSinceDetach(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandPos(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandPalmDir(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandThumbDir(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandFingerDir(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ AttachObjectToHandTransform(::NRadEngine::NRadGame::EArm) const;
    void AddObjectToHandTransform(::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveObjectToHandTransform(::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveAllObjectToHandTransforms(::NRadEngine::NRadGame::EArm);
    ::NRadEngine::CTransfQ LatestObjectToHandTransform(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector LatestObjectAttachToHandWorld(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CQuaternion LatestObjectAttachToHandWorldRotation(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector AttachGrabOffsetLocal(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector LatestGrabOffsetLocal(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector ReferenceMotionWorld(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> HoldableObject(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CPhTarget HoldableObjectBodyTarget(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CPhBody * HoldableObjectBody(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::SGrabAttachInfo HeldGrabAttachInfo(::NRadEngine::NRadGame::EArm) const;
    const ::NRadEngine::NRadGame::SMeshHit & BestDangerMeshHit(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::SGrabAttachInfo BestDangerObject(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::SGrabAttachInfo BestGrabObject(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CPhBody * BestGrabBody(::NRadEngine::NRadGame::EArm) const;
    const void AttachSurfaceData(::NRadEngine::NRadGame::EArm, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, ::NRadEngine::CPhTarget &, ::NRadEngine::CPhSamplePoint &) const;
    ::NRadEngine::C3Vector AttachedPosition(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::EArm NewestAttachedHand() const;
    ::NRadEngine::CTransfQ HandWorldTransform(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ AttachHandWorldTransform(::NRadEngine::NRadGame::EArm) const;
    unsigned int CanGrabObject(::NRadEngine::NRadGame::EArm, unsigned int) const;
    unsigned int CanUpdateGrab(::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::SR14ConstraintUtils::EAnchorBodyPart) const;
    unsigned int CanReleaseObject(::NRadEngine::NRadGame::EArm) const;
    unsigned int GripBreakDisabled(::NRadEngine::NRadGame::EArm) const;
    float ArmGrabInput(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger Danger(::NRadEngine::NRadGame::EArm) const;
    void TeleportHeldObjectsToHands();
    static ::NRadEngine::NRadGame::EArm OtherArm(::NRadEngine::NRadGame::EArm);
    void SetPlayerNav(const ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &);
    void SetRumble(const ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandController) == 5056, "sizeof NRadEngine::NRadGame::CR14HandController");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, armrays) == 0, "offsetof NRadEngine::NRadGame::CR14HandController::armrays");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, bestgrabcandidate) == 2992, "offsetof NRadEngine::NRadGame::CR14HandController::bestgrabcandidate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, bestdangercandidate) == 3312, "offsetof NRadEngine::NRadGame::CR14HandController::bestdangercandidate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, armflags) == 3632, "offsetof NRadEngine::NRadGame::CR14HandController::armflags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, danger) == 3640, "offsetof NRadEngine::NRadGame::CR14HandController::danger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, heldtouchcandidate) == 3648, "offsetof NRadEngine::NRadGame::CR14HandController::heldtouchcandidate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, heldobjects) == 3968, "offsetof NRadEngine::NRadGame::CR14HandController::heldobjects");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, prevheldbody) == 4064, "offsetof NRadEngine::NRadGame::CR14HandController::prevheldbody");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, prevheldcanmove) == 4112, "offsetof NRadEngine::NRadGame::CR14HandController::prevheldcanmove");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, handposondetach) == 4120, "offsetof NRadEngine::NRadGame::CR14HandController::handposondetach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, handgraboffsetlocalondetach) == 4144, "offsetof NRadEngine::NRadGame::CR14HandController::handgraboffsetlocalondetach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, timesincedetach) == 4168, "offsetof NRadEngine::NRadGame::CR14HandController::timesincedetach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, pregrabtimer) == 4176, "offsetof NRadEngine::NRadGame::CR14HandController::pregrabtimer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, pregrabmaxtime) == 4184, "offsetof NRadEngine::NRadGame::CR14HandController::pregrabmaxtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, grabradiusscale) == 4192, "offsetof NRadEngine::NRadGame::CR14HandController::grabradiusscale");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, prevattachpt) == 4200, "offsetof NRadEngine::NRadGame::CR14HandController::prevattachpt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, prevattachnml) == 4224, "offsetof NRadEngine::NRadGame::CR14HandController::prevattachnml");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, curattachpt) == 4248, "offsetof NRadEngine::NRadGame::CR14HandController::curattachpt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, curattachnml) == 4272, "offsetof NRadEngine::NRadGame::CR14HandController::curattachnml");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, attachphsamplept) == 4296, "offsetof NRadEngine::NRadGame::CR14HandController::attachphsamplept");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, desiredobjecttohand) == 4336, "offsetof NRadEngine::NRadGame::CR14HandController::desiredobjecttohand");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, attachobjecttohand) == 4400, "offsetof NRadEngine::NRadGame::CR14HandController::attachobjecttohand");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, latestobjecttohand) == 4464, "offsetof NRadEngine::NRadGame::CR14HandController::latestobjecttohand");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, latestattachtohandworld) == 4528, "offsetof NRadEngine::NRadGame::CR14HandController::latestattachtohandworld");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, latestattachtohandworldr) == 4552, "offsetof NRadEngine::NRadGame::CR14HandController::latestattachtohandworldr");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, offsetmap) == 4584, "offsetof NRadEngine::NRadGame::CR14HandController::offsetmap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, currentgraboffsetid) == 4664, "offsetof NRadEngine::NRadGame::CR14HandController::currentgraboffsetid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, graboffsetlock) == 4672, "offsetof NRadEngine::NRadGame::CR14HandController::graboffsetlock");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, idcounter) == 4704, "offsetof NRadEngine::NRadGame::CR14HandController::idcounter");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, grabpad_) == 4708, "offsetof NRadEngine::NRadGame::CR14HandController::grabpad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, query) == 4712, "offsetof NRadEngine::NRadGame::CR14HandController::query");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, sweeppattern) == 4720, "offsetof NRadEngine::NRadGame::CR14HandController::sweeppattern");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, playerstate) == 4776, "offsetof NRadEngine::NRadGame::CR14HandController::playerstate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, gamespace) == 4936, "offsetof NRadEngine::NRadGame::CR14HandController::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, hplayernav) == 4944, "offsetof NRadEngine::NRadGame::CR14HandController::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, rumble) == 4960, "offsetof NRadEngine::NRadGame::CR14HandController::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, tasks) == 4976, "offsetof NRadEngine::NRadGame::CR14HandController::tasks");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, teleportobjframe) == 5032, "offsetof NRadEngine::NRadGame::CR14HandController::teleportobjframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, teleportobjvel) == 5040, "offsetof NRadEngine::NRadGame::CR14HandController::teleportobjvel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController, telepad_) == 5052, "offsetof NRadEngine::NRadGame::CR14HandController::telepad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection) == 1496, "sizeof NRadEngine::NRadGame::CR14HandController::SArmRayCollection");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection, bestgrabidx) == 0, "offsetof NRadEngine::NRadGame::CR14HandController::SArmRayCollection::bestgrabidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection, bestdangeridx) == 4, "offsetof NRadEngine::NRadGame::CR14HandController::SArmRayCollection::bestdangeridx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection, rays) == 8, "offsetof NRadEngine::NRadGame::CR14HandController::SArmRayCollection::rays");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection, hits) == 200, "offsetof NRadEngine::NRadGame::CR14HandController::SArmRayCollection::hits");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SArmRayCollection, rayhitobjects) == 1064, "offsetof NRadEngine::NRadGame::CR14HandController::SArmRayCollection::rayhitobjects");
struct NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery {
public:
    ::NRadEngine::C3Vector palmpos;
    ::NRadEngine::C3Vector handdir;
    ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * lvlcs;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::COBB cobb;
    ::NRadEngine::NRadGame::SGrabAttachInfo result;
    float bestdistsq;
    ::NRadEngine::SPad<4> pad_;
    SPalmPropBodyQuery(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &, const ::NRadEngine::COBB &);
    void ProcessBody(const ::NRadEngine::CPhBody &, unsigned short);
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery) == 256, "sizeof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, palmpos) == 0, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::palmpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, handdir) == 12, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::handdir");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, lvlcs) == 24, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::lvlcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, hplayernav) == 32, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, cobb) == 48, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::cobb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, result) == 88, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::result");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, bestdistsq) == 248, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::bestdistsq");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery, pad_) == 252, "offsetof NRadEngine::NRadGame::CR14HandController::SPalmPropBodyQuery::pad_");
struct NRadEngine::NRadGame::CR14HandController::STouchRayCastTask {
public:
    unsigned int armidx;
    unsigned int rayidx;
    ::NRadEngine::CRay ray;
    ::NRadEngine::CncaGameSpace::MT * gs;
    ::NRadEngine::NRadGame::EGrabTarget types;
    ::NRadEngine::CPhId filterbybodyid;
    unsigned int dynamic;
    unsigned int cangrab;
    unsigned int canregrab;
    float maxraydist;
    unsigned int intersected;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> distresult;
    ::NRadEngine::NRadGame::SMeshHit rayresult;
    void Main();
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask) == 216, "sizeof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, armidx) == 0, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::armidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, rayidx) == 4, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::rayidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, ray) == 8, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::ray");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, gs) == 32, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::gs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, types) == 40, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::types");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, filterbybodyid) == 44, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::filterbybodyid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, dynamic) == 48, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::dynamic");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, cangrab) == 52, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::cangrab");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, canregrab) == 56, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::canregrab");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, maxraydist) == 60, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::maxraydist");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, intersected) == 64, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::intersected");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, pad_) == 68, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, distresult) == 72, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::distresult");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandController::STouchRayCastTask, rayresult) == 120, "offsetof NRadEngine::NRadGame::CR14HandController::STouchRayCastTask::rayresult");
#include "game/r14/r14components/cr14leveltouchinteractcs.h"

namespace NRadEngine { namespace NRadGame {

inline C3Vector CR14HandController::HandPalmDir(EArm arm) const
{
    const CQuaternion &q = playerstate.handtransf[arm].R();
    float ty = q.y + q.y;
    float tz = q.z + q.z;
    float tyy = q.y * ty;
    float tzz = q.z * tz;
    float txy = q.x * ty;
    float txz = q.x * tz;
    float twy = q.w * ty;
    float twz = q.w * tz;
    C3Vector dir(1.0f - (tyy + tzz), txy + twz, txz - twy);
    if (arm == eLeftArm)
        dir *= -1.0f;
    return dir;
}

}}

namespace NRadEngine { namespace NRadGame {
inline float CR14HandController::TimeSinceDetach(EArm arm) const { return timesincedetach[arm]; }
inline void CR14HandController::ForceReleaseHeldObjects(unsigned int simulatereleaseinput)
{
    ForceReleaseHeldObject(eLeftArm, simulatereleaseinput, 0);
    ForceReleaseHeldObject(eRightArm, simulatereleaseinput, 0);
}
inline SR14DangerUtils::ER14BioDanger CR14HandController::Danger(EArm arm) const { return danger[arm]; }
inline unsigned int CR14HandController::AttachedThisFrame(EArm arm) const { return armflags[arm].True(1); }
inline unsigned int CR14HandController::IsHoldingObject(EArm arm) const
{
    unsigned int result = heldobjects[arm].Valid();
    return result;
}
inline unsigned int CR14HandController::IsHoldingObject() const { return IsHoldingObject(eLeftArm) || IsHoldingObject(eRightArm); }
inline unsigned int CR14HandController::IsHoldingMoveableObject(EArm arm) const { return IsHoldingObject(arm) && !IsHoldingStaticObject(arm); }
inline CComponentHandle<CR14TouchInteractCS> CR14HandController::HoldableObject(EArm arm) const { return heldobjects[arm]; }
inline SGrabAttachInfo CR14HandController::BestGrabObject(EArm arm) const { return bestgrabcandidate[arm]; }
inline SGrabAttachInfo CR14HandController::BestDangerObject(EArm arm) const { return bestdangercandidate[arm]; }
inline const SMeshHit & CR14HandController::BestDangerMeshHit(EArm arm) const { return armrays[arm].hits[armrays[arm].bestdangeridx]; }
inline void CR14HandController::SetRumble(const CLocalComponentHandle<CR14RumbleCS> &r) { rumble = r; }
inline EArm CR14HandController::OtherArm(EArm arm) { return static_cast<EArm>(1 - arm); }
}}
#include "game/r14/r14components/cr14touchinteractcs.h"

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14HandController::MoveablePriority(EArm arm) const {
    if (!heldobjects[arm].Valid())
        return (unsigned __int64)-1;
    const CR14TouchInteractCS::MT *cs = heldobjects[arm].ComponentSystem<CR14TouchInteractCS>();
    return cs->MoveablePriority(heldobjects[arm].Component());
}
}}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14HandController::HandPos(EArm arm) const { return playerstate.handtransf[arm].T(); }
inline C3Vector CR14HandController::HandThumbDir(EArm arm) const {
    C3Vector dir = playerstate.handtransf[arm].R().LeftMultUnitY();
    return dir;
}
inline C3Vector CR14HandController::HandFingerDir(EArm arm) const {
    C3Vector dir = playerstate.handtransf[arm].R().LeftMultUnitZ();
    return dir;
}
}}
