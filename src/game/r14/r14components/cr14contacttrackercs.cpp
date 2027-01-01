#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/phevents.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "physics/cphsystem.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
 extern const unsigned __int64 kThrowDebugLog;}
namespace NRadEngine {
extern const unsigned __int64 kThrowDebugLog;
}

namespace NRadEngine {
extern const unsigned __int64 kThrowDebugLog;
namespace NRadGame {
unsigned int CR14ContactTrackerCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec)
{
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    CPhTarget primarytarget = contact->Body(0);
    CPhTarget othertarget = contact->Body(1);
    CComponentHandle<CPhysicsCS> primaryhandle = CPhysicsCS::ComponentFromBody(primarytarget.ResolveBody());
    CComponentHandle<CPhysicsCS> otherhandle = CPhysicsCS::ComponentFromBody(othertarget.ResolveBody());
    CPhysicsCS::MT *primaryphysicscs = primaryhandle.ComponentSystem<CPhysicsCS>();
    CPhysicsCS::MT *otherphysicscs = otherhandle.ComponentSystem<CPhysicsCS>();
    if (!primaryphysicscs || !otherphysicscs)
        return 0;
    SR14ContactTrackerContactData contactdata;
    contactdata.actornamebodyzero = primaryphysicscs->ActorName(primaryhandle.Component());
    contactdata.actornamebodyone = otherphysicscs->ActorName(otherhandle.Component());
    SActorGUID sactorgbodyzero = CPhysicsCS::ActorFromBody(primarytarget.ResolveBody());
    SActorGUID sactorgbodyone = CPhysicsCS::ActorFromBody(othertarget.ResolveBody());
    contactdata.gszero = sactorgbodyzero.gamespace;
    contactdata.gsone = sactorgbodyone.gamespace;
    contactdata.actornodeidzero = gamespace->GameSpaceMT(contactdata.gszero)->ActorNodeID(sactorgbodyzero.actor);
    contactdata.actornodeidone = gamespace->GameSpaceMT(contactdata.gsone)->ActorNodeID(sactorgbodyone.actor);
    contactdata.isdynamicbodyzero = primarytarget.ResolveBody()->DynamicMode();
    contactdata.isdynamicbodyone = othertarget.ResolveBody()->DynamicMode();
    contactdata.contactpoint = contact->PointOfCollision();
    contactdata.contactnormal = contact->Normal(0);
    contactdata.impactvelocity = contact->ImpactVelocity(0);
    contactdata.closingvelocity = contact->ClosingVelocity(0);
    contactdata.impactspeed = contact->ImpactSpeed();
    float speedmultiplier = 1.0f;
    if (contactdata.actornamebodyzero == CR14Utils::kActorIDPlayer || contactdata.actornamebodyone == CR14Utils::kActorIDPlayer) {
        speedmultiplier = 0.2f;
        if (kThrowDebugLog)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Collision involves player, applying contact speed multiplier (%f).", speedmultiplier); } while (0);
    }
    if (contactdata.impactspeed < 0.75f * speedmultiplier && kThrowDebugLog) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Ignoring contact, impact speed (%f) did not exceed the threshold (%f).", contactdata.impactspeed, 0.75f * speedmultiplier); } while (0);
        return 0;
    }
    mostrecentcontactdata = contactdata;
    if (contacts.Used() >= contacts.Max()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Ignored physics contact in R14ContactTracker due to exceeding limit (%i)!", contacts.Max()); } while (0);
        return 0;
    }
    for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
        if (thrownactors[idx].hascontacted)
            continue;
        if (thrownactors[idx].actornodeid == contactdata.actornodeidone || thrownactors[idx].actornodeid == contactdata.actornodeidzero) {
            if (kThrowDebugLog) {
                if (primarytarget.ResolveBody()->StaticMode() || othertarget.ResolveBody()->StaticMode())
                    return 0;
                if (contactdata.actornamebodyzero == kEmptySymbol)
                    contactdata.actornamebodyzero = contactdata.actornodeidzero;
                if (contactdata.actornamebodyone == kEmptySymbol)
                    contactdata.actornamebodyone = contactdata.actornodeidone;
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[COLLISION] Detected contact between [%s] and [%s].", contactdata.actornamebodyzero.String(), contactdata.actornamebodyone.String()); } while (0);
            }
        }
    }
    contacts.Grow(contactdata);
    return 0;
}
}
}
namespace NRadEngine {
namespace NRadGame {
unsigned int CR14ContactTrackerCS::ObjectThrownNearActor(CncaGameSpace::MT *gs, CSymbol64 actor, CSymbol64 thrownactor)
{
    CComponentHandle<CModelCS> targetmodelhandle;
    targetmodelhandle.Find(gs, actor, kEmptySymbol);
    CModelCS::MT *targetmodelcs = targetmodelhandle.ComponentSystem<CModelCS>();
    if (!targetmodelcs || !targetmodelhandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ContactTrackerCS cannot find a model component system for actor: %s", actor.String()); } while (0);
        return 0;
    }
    unsigned int jidx = targetmodelcs->JointIndex(targetmodelhandle.Component(), RAD_SYM("EXP_C1_Spine1"));
    CTransfQ widexform = targetmodelcs->ComputeJointToWorldTransfQ(targetmodelhandle.Component(), jidx);
    CSphere widesph(widexform.T(), 3.0f);
    for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
        if (thrownactor != thrownactors[idx].actorname && thrownactor != kEmptySymbol)
            continue;
        if (prevgrabbedactorleft.actornodeid == thrownactors[idx].actornodeid || prevgrabbedactorright.actornodeid == thrownactors[idx].actornodeid)
            continue;
        CncaGameSpace::MT *throwngs = gs->GameSpaceMT(thrownactors[idx].actorgs);
        if (!throwngs)
            continue;
        SActor sactor;
        throwngs->LocalActor(thrownactors[idx].actornodeid, sactor);
        CComponentHandle<CPhysicsCS> thrownphyshandle;
        thrownphyshandle.Find(throwngs, sactor, kEmptySymbol);
        if (!thrownphyshandle.Valid())
            continue;
        CPhysicsCS::MT *thrownphyscs = thrownphyshandle.ComponentSystem<CPhysicsCS>();
        if (!thrownphyscs->Enabled(thrownphyshandle.Component()))
            continue;
        CSphere thrownboundsph = thrownphyscs->WorldBoundingSphere(thrownphyshandle.Component());
        if (widesph.Intersects(thrownboundsph)) {
            CComponentHandle<CTransformCS> thrownxformhandle;
            thrownxformhandle.Find(throwngs, sactor, kEmptySymbol);
            if (!thrownxformhandle.Valid())
                continue;
            CTransformCS::MT *thrownxformcs = thrownxformhandle.ComponentSystem<CTransformCS>();
            C3Vector thrownpos = thrownxformcs->ComputeLocalToWorldTransfQ(thrownxformhandle.Component()).T();
            C3Vector velocity = thrownphyscs->LocalVelocity(thrownphyshandle.Component());
            float speed = velocity.Mag();
            C3Vector velocitydirection = velocity.Normalized();
            C3Vector directiontotarget = widexform.T() - thrownpos;
            directiontotarget.Normalize();
            if (speed > 0.5f) {
                thrownwideproximityactordata.actorname = kEmptySymbol;
                thrownwideproximityactordata.actornodeid = kEmptySymbol;
                thrownwideproximityactordata.actorgs = kEmptySymbol;
                thrownwideproximityactordata.hascontacted = 0;
                float dotresult = velocitydirection.Dot(directiontotarget);
                if (dotresult > 0.7f) {
                    if (kThrowDebugLog)
                        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[THROW WIDE DETECTION]:\n\tActor Name:            %s\n\tThrown Actor Name:     %s\n\tThrown Actor Node ID:  %s\n\tThrown Gamespace:      %s\n", actor.String(), thrownactors[idx].actorname.String(), thrownactors[idx].actornodeid.String(), thrownactors[idx].actorgs.String()); } while (0);
                    if (thrownwideproximityactordata.actornodeid == kEmptySymbol) {
                        thrownwideproximityactordata.actorname = thrownactors[idx].actorname;
                        thrownwideproximityactordata.actornodeid = thrownactors[idx].actornodeid;
                        thrownwideproximityactordata.actorgs = thrownactors[idx].actorgs;
                        thrownwideproximityactordata.hascontacted = thrownactors[idx].hascontacted;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14ContactTrackerCS::ObjectThrownAtActor(CncaGameSpace::MT *gs, CSymbol64 actor, CSymbol64 thrownactor)
{
    CComponentHandle<CModelCS> targetmodelhandle;
    targetmodelhandle.Find(gs, actor, kEmptySymbol);
    CModelCS::MT *targetmodelcs = targetmodelhandle.ComponentSystem<CModelCS>();
    if (!targetmodelcs || !targetmodelhandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ContactTrackerCS cannot find a model component system for actor: %s", actor.String()); } while (0);
        return 0;
    }
    unsigned int pelvisjointidx = targetmodelcs->JointIndex(targetmodelhandle.Component(), RAD_SYM("EXP_C1_Pelvis2"));
    unsigned int spinejointidx = targetmodelcs->JointIndex(targetmodelhandle.Component(), RAD_SYM("EXP_C1_Spine2"));
    if (pelvisjointidx == (unsigned int)-1)
        pelvisjointidx = targetmodelcs->JointIndex(targetmodelhandle.Component(), RAD_SYM("EXP_C1_Pelvis1"));
    CTransfQ alertxform = targetmodelcs->ComputeJointToWorldTransfQ(targetmodelhandle.Component(), pelvisjointidx);
    CTransfQ targetxform = targetmodelcs->ComputeJointToWorldTransfQ(targetmodelhandle.Component(), spinejointidx);
    CSphere alertsph(alertxform.T(), 1.25f);
    for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
        if (thrownactor != thrownactors[idx].actorname && thrownactor != kEmptySymbol)
            continue;
        if (thrownactors[idx].hascontacted)
            continue;
        if (prevgrabbedactorleft.actornodeid == thrownactors[idx].actornodeid || prevgrabbedactorright.actornodeid == thrownactors[idx].actornodeid)
            continue;
        CncaGameSpace::MT *throwngs = gs->GameSpaceMT(thrownactors[idx].actorgs);
        if (!throwngs)
            continue;
        SActor sactor;
        throwngs->LocalActor(thrownactors[idx].actornodeid, sactor);
        CComponentHandle<CPhysicsCS> thrownphyshandle;
        thrownphyshandle.Find(throwngs, sactor, kEmptySymbol);
        CPhysicsCS::MT *thrownphyscs = thrownphyshandle.ComponentSystem<CPhysicsCS>();
        if (!thrownphyscs || !thrownphyshandle.Valid())
            continue;
        if (!thrownphyscs->Enabled(thrownphyshandle.Component()))
            continue;
        CSphere thrownboundsph = thrownphyscs->WorldBoundingSphere(thrownphyshandle.Component());
        if (alertsph.Intersects(thrownboundsph)) {
            CComponentHandle<CTransformCS> thrownxformhandle;
            thrownxformhandle.Find(throwngs, sactor, kEmptySymbol);
            CTransformCS::MT *thrownxformcs = thrownxformhandle.ComponentSystem<CTransformCS>();
            if (!thrownxformcs || !thrownxformhandle.Valid())
                continue;
            C3Vector thrownpos = thrownxformcs->ComputeLocalToWorldTransfQ(thrownxformhandle.Component()).T();
            C3Vector velocity = thrownphyscs->LocalVelocity(thrownphyshandle.Component());
            float speed = velocity.Mag();
            C3Vector velocitydirection = velocity.Normalized();
            C3Vector targetpos = targetxform.T();
            C3Vector directiontotarget = targetpos - thrownpos;
            directiontotarget.Normalize();
            if (speed > 1.0f) {
                thrownproximityactordata.actorname = kEmptySymbol;
                thrownproximityactordata.actornodeid = kEmptySymbol;
                thrownproximityactordata.actorgs = kEmptySymbol;
                thrownproximityactordata.hascontacted = 0;
                float dotresult = velocitydirection.Dot(directiontotarget);
                if (dotresult > 0.7f) {
                    if (kThrowDebugLog)
                        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[THROW DETECTION]:\n\tActor Name:            %s\n\tThrown Actor Name:     %s\n\tThrown Actor Node ID:  %s\n\tThrown Gamespace:      %s\n", actor.String(), thrownactors[idx].actorname.String(), thrownactors[idx].actornodeid.String(), thrownactors[idx].actorgs.String()); } while (0);
                    if (thrownproximityactordata.actornodeid == kEmptySymbol) {
                        thrownproximityactordata.actorname = thrownactors[idx].actorname;
                        thrownproximityactordata.actornodeid = thrownactors[idx].actornodeid;
                        thrownproximityactordata.actorgs = thrownactors[idx].actorgs;
                        thrownproximityactordata.hascontacted = thrownactors[idx].hascontacted;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14ContactTrackerCS::ObjectContactedActor(CSymbol64 actor, CSymbol64 thrownactor, unsigned int dynamics, unsigned int statics, unsigned int thrownonly)
{
    if (!thrownonly) {
        SR14ContactTrackerContactData contact = mostrecentcontactdata;
        if (!statics && !(contact.isdynamicbodyzero && contact.isdynamicbodyone))
            return 0;
        if (!dynamics && contact.isdynamicbodyzero && contact.isdynamicbodyone)
            return 0;
        if (!((actor == contact.actornodeidzero || actor == contact.actornodeidone) &&
              (thrownactor == contact.actornodeidzero || thrownactor == contact.actornodeidone || thrownactor == kEmptySymbol)))
            return 0;
        if (kThrowDebugLog)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[COLLISION DETECTED] detected between [%s] and [%s].", actor.String(), thrownactor.String()); } while (0);
        mostrecentcontactdata = SR14ContactTrackerContactData();
        return 1;
    } else {
        for (unsigned __int64 idx = 0; idx < contacts.Used(); ++idx) {
            SR14ContactTrackerContactData contact = contacts[idx];
            if (!statics && !(contact.isdynamicbodyzero && contact.isdynamicbodyone))
                return 0;
            if (!dynamics && contact.isdynamicbodyzero && contact.isdynamicbodyone)
                return 0;
            if ((actor == contact.actornamebodyzero || actor == contact.actornamebodyone) &&
                (thrownactor == contact.actornamebodyzero || thrownactor == contact.actornamebodyone || thrownactor == kEmptySymbol)) {
                for (unsigned __int64 j = 0; j < thrownactors.Used(); ++j) {
                    if (!thrownactors[j].hascontacted &&
                        (thrownactors[j].actornodeid == contact.actornodeidone || thrownactors[j].actornodeid == contact.actornodeidzero)) {
                        thrownactors[j].hascontacted = 1;
                        mostrecentthrowncontactdata = contacts[idx];
                        CSymbol64 namezero = contact.actornamebodyzero == kEmptySymbol ? contact.actornodeidzero : contact.actornamebodyzero;
                        CSymbol64 nameone = contact.actornamebodyone == kEmptySymbol ? contact.actornodeidone : contact.actornamebodyone;
                        if (kThrowDebugLog)
                            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[REACT TO COLLISION] detected between [%s] and [%s] (%i).", namezero.String(), nameone.String(), (int)idx); } while (0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14ContactTrackerCS::GetContactPoint(CSymbol64 actor, CSymbol64 thrownactor) {
    SR14ContactTrackerContactData contact = mostrecentthrowncontactdata;
    if ((actor == contact.actornamebodyzero || actor == contact.actornamebodyone) &&
        (thrownactor == contact.actornamebodyzero || thrownactor == contact.actornamebodyone || thrownactor == kEmptySymbol))
        return contact.contactpoint;
    return C3Vector::zero;
}
C3Vector CR14ContactTrackerCS::GetContactNormal(CSymbol64 actor, CSymbol64 thrownactor) {
    SR14ContactTrackerContactData contact = mostrecentthrowncontactdata;
    if ((actor == contact.actornamebodyzero || actor == contact.actornamebodyone) &&
        (thrownactor == contact.actornamebodyzero || thrownactor == contact.actornamebodyone || thrownactor == kEmptySymbol))
        return contact.contactnormal;
    return C3Vector::zero;
}
int CR14ContactTrackerCS::InitContactTrackerCI(SR14ContactTrackerCI &ci, const SR14ContactTrackerCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

SR14ThrownObjectTrackerData::SR14ThrownObjectTrackerData()
    : actorname(kEmptySymbol)
    , actornodeid(kEmptySymbol)
    , actorgs(kEmptySymbol)
    , hascontacted(0)
    , pad_(0)
{
}

CR14ContactTrackerCS::CR14ContactTrackerCS(const ::NRadEngine::CComponentSystemInit &init)
    : ::NRadEngine::CComponentSystem(init)
    , collcallback(-1)
    , datatable(nullptr)
{
}

}}

namespace NRadEngine {
namespace NRadGame {
CR14ContactTrackerCS::~CR14ContactTrackerCS()
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14ContactTrackerCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14ContactTrackerCS::InitContactTrackerCI, 0);
    if (erval != 0)
        return erval;
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14ContactTrackerCS, &CR14ContactTrackerCS::PhysicsBodyImpactCB>(this));
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14ContactTrackerCS::Shutdown()
{
    if (collcallback != (unsigned __int64)-1) {
        CGlobal<CPhSystem>(0)->EventDB().UnregisterListener<SPhCollisionEventRecord>(collcallback);
        collcallback = (unsigned __int64)-1;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ContactTrackerCS::Update()
{
    contacts.RemoveAll();
    CComponentHandle<CR14PlayerNavCS> hplayernav;
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    if (!playernavcs) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ContactTrackerCS couldn't find a valid CR14PlayerNavCS."); } while (0);
        return;
    }
    unsigned int updatethrownlist = 0;
    CComponentHandle<CR14TouchInteractCS> ltouchhandle = playernavcs->HoldableObject(hplayernav.Component(), eLeftArm);
    CR14TouchInteractCS::MT *ltouchcs = ltouchhandle.ComponentSystem<CR14TouchInteractCS>();
    if (ltouchcs && ltouchhandle.Valid()) {
        if (ltouchcs->ActorName(ltouchhandle.Component()) != RAD_SYM("scanner_tablet") &&
            ltouchcs->ActorName(ltouchhandle.Component()) != RAD_SYM("scanner_tab_left") &&
            ltouchcs->ActorName(ltouchhandle.Component()) != RAD_SYM("objective_menu_physics") &&
            ltouchcs->ActorName(ltouchhandle.Component()) != RAD_SYM("dialogue_menu_physics") &&
            ltouchcs->ActorName(ltouchhandle.Component()) != RAD_SYM("scanner_tab_right"))
          if (ltouchcs->CanPlayerMoveObject(ltouchhandle.Component()))
            if (prevgrabbedactorleft.actornodeid == kEmptySymbol) {
            prevgrabbedactorleft.actorname = ltouchcs->ActorName(ltouchhandle.Component());
            prevgrabbedactorleft.actornodeid = ltouchcs->ActorNodeID(ltouchhandle.Component());
            prevgrabbedactorleft.actorgs = ltouchhandle.GamespaceMT()->LevelName();
            prevgrabbedactorleft.hascontacted = 0;
            if (kThrowDebugLog)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEFT HAND GRAB DETECTION]:\n\tActor Name:            %s\n\tActor Node ID:         %s\n\tActor Gamespace:       %s\n", prevgrabbedactorleft.actorname.String(), prevgrabbedactorleft.actornodeid.String(), prevgrabbedactorleft.actorgs.String()); } while (0);
        }
    } else if (prevgrabbedactorleft.actornodeid != kEmptySymbol) {
        if (kThrowDebugLog)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEFT HAND RELEASE DETECTION]:\n\tActor Name:            %s\n\tActor Node ID:         %s\n\tActor Gamespace:       %s\n", prevgrabbedactorleft.actorname.String(), prevgrabbedactorleft.actornodeid.String(), prevgrabbedactorleft.actorgs.String()); } while (0);
        unsigned int actornotalreadybeingtracked = 1;
        for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
            if (thrownactors[idx].actornodeid == prevgrabbedactorleft.actornodeid) {
                actornotalreadybeingtracked = 0;
                thrownactors[idx].hascontacted = 0;
            }
        }
        if (actornotalreadybeingtracked) {
            if (thrownactors.Used() == 8)
                thrownactors.Remove(0);
            thrownactors.Grow(prevgrabbedactorleft);
            updatethrownlist = 1;
        }
        prevgrabbedactorleft.actorname = kEmptySymbol;
        prevgrabbedactorleft.actornodeid = kEmptySymbol;
        prevgrabbedactorleft.actorgs = kEmptySymbol;
        prevgrabbedactorleft.hascontacted = 0;
    }
    CComponentHandle<CR14TouchInteractCS> rtouchhandle = playernavcs->HoldableObject(hplayernav.Component(), eRightArm);
    CR14TouchInteractCS::MT *rtouchcs = rtouchhandle.ComponentSystem<CR14TouchInteractCS>();
    if (rtouchcs && rtouchhandle.Valid()) {
        if (rtouchcs->ActorName(rtouchhandle.Component()) != RAD_SYM("scanner_tablet") &&
            rtouchcs->ActorName(rtouchhandle.Component()) != RAD_SYM("scanner_tab_left") &&
            rtouchcs->ActorName(rtouchhandle.Component()) != RAD_SYM("objective_menu_physics") &&
            rtouchcs->ActorName(rtouchhandle.Component()) != RAD_SYM("dialogue_menu_physics") &&
            rtouchcs->ActorName(rtouchhandle.Component()) != RAD_SYM("scanner_tab_right"))
          if (rtouchcs->CanPlayerMoveObject(rtouchhandle.Component()))
            if (prevgrabbedactorright.actornodeid == kEmptySymbol) {
            prevgrabbedactorright.actorname = rtouchcs->ActorName(rtouchhandle.Component());
            prevgrabbedactorright.actornodeid = rtouchcs->ActorNodeID(rtouchhandle.Component());
            prevgrabbedactorright.actorgs = rtouchhandle.GamespaceMT()->LevelName();
            prevgrabbedactorright.hascontacted = 0;
            if (kThrowDebugLog)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[RIGHT HAND GRAB DETECTION]:\n\tActor Name:            %s\n\tActor Node ID:         %s\n\tActor Gamespace:       %s\n", prevgrabbedactorright.actorname.String(), prevgrabbedactorright.actornodeid.String(), prevgrabbedactorright.actorgs.String()); } while (0);
        }
    } else if (prevgrabbedactorright.actornodeid != kEmptySymbol) {
        if (kThrowDebugLog && prevgrabbedactorright.actorname != kEmptySymbol)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[RIGHT HAND RELEASE DETECTION]:\n\tActor Name:            %s\n\tActor Node ID:         %s\n\tActor Gamespace:       %s\n", prevgrabbedactorright.actorname.String(), prevgrabbedactorright.actornodeid.String(), prevgrabbedactorright.actorgs.String()); } while (0);
        unsigned int actornotalreadybeingtracked = 1;
        for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
            if (thrownactors[idx].actornodeid == prevgrabbedactorright.actornodeid) {
                actornotalreadybeingtracked = 0;
                thrownactors[idx].hascontacted = 0;
            }
        }
        if (actornotalreadybeingtracked) {
            if (thrownactors.Used() == 8)
                thrownactors.Remove(0);
            thrownactors.Grow(prevgrabbedactorright);
            updatethrownlist = 1;
        }
        prevgrabbedactorright.actorname = kEmptySymbol;
        prevgrabbedactorright.actornodeid = kEmptySymbol;
        prevgrabbedactorright.actorgs = kEmptySymbol;
        prevgrabbedactorright.hascontacted = 0;
    }
    if (kThrowDebugLog && updatethrownlist) {
        for (unsigned __int64 idx = 0; idx < thrownactors.Used(); ++idx) {
            if (thrownactors[idx].actorname == kEmptySymbol)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[THROW TRACKING] Tracking thrown object at index %i (nodeid): [%s]", (int)idx, thrownactors[idx].actornodeid.String()); } while (0);
            else
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[THROW TRACKING] Tracking thrown object at index %i (name): [%s]", (int)idx, thrownactors[idx].actorname.String()); } while (0);
        }
    }
}
}
}
