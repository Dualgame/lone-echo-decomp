#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include <stddef.h>
namespace NRadEngine { class CPhBody; }
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { struct SDynRayQueryResults; }
namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { namespace NRadGame {
class CR14PlayerPhysics {
public:
    struct SCollisionRec;
    struct SCollisionRec {
        struct SCollider;
        SCollisionRec();
        ::NRadEngine::C3Vector coln;
        ::NRadEngine::C3Vector poc;
        unsigned int staticcol;
        ::NRadEngine::SPad<4> pad;
        struct SCollider {
            SCollider();
            ::NRadEngine::CPhBody * body;
            ::NRadEngine::C3Vector prevvel;
            float mass;
        };
        ::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider cola;
        ::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider colb;
    };
    ::NRadEngine::CncaGameSpace::MT * gamespace;
    ::NRadEngine::SActor actor;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hxf;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> phhandle;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> hr14body;
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::CTransfQ transf;
    ::NRadEngine::C3Vector vel;
    ::NRadEngine::C3Vector colimpulse;
    unsigned int collided;
    unsigned int collslowdownactive;
    ::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec lcol;
    unsigned __int64 collcallback;
    ::NRadEngine::C3Vector simulationvel;
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger danger;
    ::NRadEngine::NRadGame::SMeshHit dangerhit;
    ::NRadEngine::CSymbol64 impactgamespace;
    unsigned int highimpact;
    unsigned int warped;
    unsigned __int64 constraintid;
    unsigned __int64 palmconstraintid;
    struct {
    public:
        ::NRadEngine::C3Vector lasttargethead;
        ::NRadEngine::C3Vector lasttargetpalm[2];
        ::NRadEngine::SPad<4> fourmorebytes_;
        unsigned __int64 handthatmovedheadthisframe;
    } handheadcon;
    unsigned int enabled;
    unsigned int movementdisabled;
    ::NRadEngine::CSymbol64 defaultdrivername;
    float prevvelmag;
    ::NRadEngine::SPad<4> paddymcguiness_;
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
public:
    CR14PlayerPhysics();
    ~CR14PlayerPhysics();
    int Initialize(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::SActor, ::NRadEngine::CSymbol64);
    int Finalize();
    int RemoveReferences();
    int Shutdown();
    void OnEnabled();
    void OnDisabled();
    void RegisterConstraint();
    void UnregisterConstraint();
    static void Constraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    static void PalmConstraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void Update(float, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &);
    void UpdateAfterPhysics(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    int SaveLoad(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::C3Vector Position() const;
    ::NRadEngine::C3Vector Velocity() const;
    ::NRadEngine::C3Vector SimulationVelocity() const;
    ::NRadEngine::C3Vector ColImpulse() const;
    unsigned int Collided() const;
    unsigned int LastCollisionStatic() const;
    unsigned int SlowDownActive() const;
    const ::NRadEngine::CSphere & BoundingSphere() const;
    ::NRadEngine::CPhTarget DriverBodyTarget() const;
    unsigned int CanMoveBody(const ::NRadEngine::CPhBody &) const;
    float BodyStrain() const;
    unsigned int CollidedHighImpact() const;
    ::NRadEngine::CSymbol64 HighImpactGamespace() const;
    unsigned __int64 HandThatMovedHeadThisFrame() const;
    unsigned int MovementDisabled() const;
    float Priority() const;
    void SetPosition(const ::NRadEngine::C3Vector &);
    void SetRotation(const ::NRadEngine::CQuaternion &);
    void SetVelocity(const ::NRadEngine::C3Vector &);
    void DisableMovement(unsigned int);
    void SyncToPhysicsSystem();
    unsigned int IntersectDynamicBody(::NRadEngine::CRay, ::NRadEngine::SDynRayQueryResults &) const;
    void SwitchToDriver(::NRadEngine::CSymbol64);
    void Translate(const ::NRadEngine::C3Vector &);
    void Teleport(const ::NRadEngine::CTransfQ &);
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger Danger() const;
    const ::NRadEngine::NRadGame::SMeshHit & DangerHit() const;
    void SetDangerHit(const ::NRadEngine::NRadGame::SMeshHit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerPhysics) == 448, "sizeof NRadEngine::NRadGame::CR14PlayerPhysics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, gamespace) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, actor) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, hxf) == 16, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, phhandle) == 32, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::phhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, hr14body) == 48, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::hr14body");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, sphere) == 64, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::sphere");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, transf) == 80, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::transf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, vel) == 112, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::vel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, colimpulse) == 124, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::colimpulse");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, collided) == 136, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::collided");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, collslowdownactive) == 140, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::collslowdownactive");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, lcol) == 144, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::lcol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, collcallback) == 224, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, simulationvel) == 232, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::simulationvel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, danger) == 244, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::danger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, dangerhit) == 248, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::dangerhit");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, impactgamespace) == 344, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::impactgamespace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, highimpact) == 352, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::highimpact");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, warped) == 356, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::warped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, constraintid) == 360, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, palmconstraintid) == 368, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::palmconstraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, handheadcon) == 376, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::handheadcon");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, enabled) == 424, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::enabled");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, movementdisabled) == 428, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::movementdisabled");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, defaultdrivername) == 432, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::defaultdrivername");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, prevvelmag) == 440, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::prevvelmag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics, paddymcguiness_) == 444, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::paddymcguiness_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec) == 80, "sizeof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, coln) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::coln");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, poc) == 12, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::poc");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, staticcol) == 24, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::staticcol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, pad) == 28, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, cola) == 32, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::cola");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec, colb) == 56, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::colb");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider) == 24, "sizeof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider, body) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider::body");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider, prevvel) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider::prevvel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider, mass) == 20, "offsetof NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider::mass");

namespace NRadEngine {
inline void NRadGame::CR14PlayerPhysics::DisableMovement(unsigned int on) { movementdisabled = on; }
}

#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerPhysics::CanMoveBody(const CPhBody &body) const {
    const CPhBody *driver = DriverBodyTarget().ResolveBody();
    if (driver == nullptr)
        return 0;
    return !body.StaticMode() && !body.EffectBody() && body.Priority() <= driver->Priority();
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollisionRec() : coln(0.0f), poc(0.0f), staticcol(0) {}
inline NRadEngine::NRadGame::CR14PlayerPhysics::SCollisionRec::SCollider::SCollider() : body(nullptr), prevvel(0.0f), mass(0.0f) {}

inline ::NRadEngine::C3Vector NRadEngine::NRadGame::CR14PlayerPhysics::ColImpulse() const { return colimpulse; }
inline ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger NRadEngine::NRadGame::CR14PlayerPhysics::Danger() const { return danger; }
inline const ::NRadEngine::NRadGame::SMeshHit & NRadEngine::NRadGame::CR14PlayerPhysics::DangerHit() const { return dangerhit; }
inline void NRadEngine::NRadGame::CR14PlayerPhysics::SetDangerHit(const ::NRadEngine::NRadGame::SMeshHit &a0) { dangerhit = a0; }
inline unsigned int NRadEngine::NRadGame::CR14PlayerPhysics::SlowDownActive() const { return collslowdownactive; }
