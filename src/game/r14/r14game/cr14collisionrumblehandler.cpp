#include "game/r14/r14game/cr14collisionrumblehandler.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/phevents.h"
#include "essentials/safecast.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
namespace NRadEngine {
extern const float kPropCollisionVelocityScalar;
extern const float kPropCollisionMinAmplitude;
extern const float kPropCollisionDuration;
namespace NRadGame {
unsigned int CR14CollisionRumbleHandler::PhysicsBodyContactCB(const SPhCollisionEventRecord &rec)
{
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    const unsigned int otheridx = rec.bodyidx == 0 ? 1 : 0;
    CPhBody *b = contact->Body(rec.bodyidx).ResolveBody();
    CPhBody *otherb = contact->Body(otheridx).ResolveBody();
    if (!b || !otherb)
        return 0;
    CR14PlayerNavCS::MT *pncs = playernav.ComponentSystem<CR14PlayerNavCS>();
    const unsigned int canmove = pncs->CanMoveBody(playernav.Component(), *b);
    if (!canmove)
        return 0;
    const unsigned int leftarmheld = pncs->IsHoldingObject(playernav.Component(), eLeftArm);
    const unsigned int rightarmheld = pncs->IsHoldingObject(playernav.Component(), eRightArm);
    const unsigned int lefthandcollides = pncs->PalmCollides(eLeftArm);
    const unsigned int righthandcollides = pncs->PalmCollides(eRightArm);
    if (!(leftarmheld || rightarmheld || lefthandcollides || righthandcollides))
        return 0;
    const float speed = contact->ClosingVelocity(rec.bodyidx).Mag();
    SR14RumbleData sdata;
    sdata.seconds = kPropCollisionDuration;
    const float amplitude = CMath::Max(kPropCollisionMinAmplitude, CMath::Saturate(speed * kPropCollisionVelocityScalar));
    CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
    if (b->Context() && b->Context()->IsType<CPhysicsCS::MT>()) {
        CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(b->Context());
        SCompactPoolHandle physhandle(uint32_(b->IntContext()));
        CLocalComponentHandle<CPhysicsCS> bodyphys;
        bodyphys.Set(physicscs, physhandle);
        if (leftarmheld) {
            CComponentHandle<CR14TouchInteractCS> touch = pncs->HoldableObject(playernav.Component(), eLeftArm);
            CR14TouchInteractCS::MT *tics = touch.ComponentSystem<CR14TouchInteractCS>();
            CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(touch.Component());
            if (phys == bodyphys) {
                sdata.lefttouchmotor.amplitude = amplitude;
                rcs->DeferredShake(rumble.Component(), sdata);
                return 0;
            }
        }
        if (rightarmheld) {
            CComponentHandle<CR14TouchInteractCS> touch = pncs->HoldableObject(playernav.Component(), eRightArm);
            CR14TouchInteractCS::MT *tics = touch.ComponentSystem<CR14TouchInteractCS>();
            CLocalComponentHandle<CPhysicsCS> phys = tics->Physics(touch.Component());
            if (phys == bodyphys) {
                sdata.righttouchmotor.amplitude = amplitude;
                rcs->DeferredShake(rumble.Component(), sdata);
                return 0;
            }
        }
    } else if (b) {
        if (lefthandcollides) {
            const CPhTarget handbody = pncs->PalmBody(eLeftArm);
            if (b->Target() == handbody) {
                sdata.lefttouchmotor.amplitude = amplitude;
                rcs->DeferredShake(rumble.Component(), sdata);
                return 0;
            }
        }
        if (righthandcollides) {
            const CPhTarget handbody = pncs->PalmBody(eRightArm);
            if (b->Target() == handbody) {
                sdata.righttouchmotor.amplitude = amplitude;
                rcs->DeferredShake(rumble.Component(), sdata);
                return 0;
            }
        }
    }
    return 0;
}
}}

#include "game/r14/r14game/cr14collisionrumblehandler.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14CollisionRumbleHandler::Initialize(CncaGameSpace *globalgs) {
    if (!initialized) {
        CEventDB &db = CGlobal<CPhSystem>(0)->EventDB();
        cbcont = db.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14CollisionRumbleHandler, &CR14CollisionRumbleHandler::PhysicsBodyContactCB>(this));
        initialized = 1;
    }
    rumble.Find(globalgs->GetMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    playernav.Find(globalgs->GetMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
}
}}

#include "game/r14/r14game/cr14collisionrumblehandler.h"
namespace NRadEngine { namespace NRadGame {
CR14CollisionRumbleHandler::~CR14CollisionRumbleHandler() {
    if (cbcont != (unsigned __int64)-1) {
        CGlobal<CPhSystem>::Instance()->EventDB().UnregisterListener<SPhCollisionEventRecord>(cbcont);
        cbcont = (unsigned __int64)-1;
    }
}
}}
