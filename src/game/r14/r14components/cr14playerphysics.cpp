#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/properties/cpropertylist.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14playerphysics.h"
#include "game/cgamesavestream.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/phevents.h"

namespace NRadEngine { namespace NRadGame {
static unsigned int kEnablePalmCollision = 1;
}}

namespace NRadEngine {
extern const float kMinDynamicVolCompare;
extern const float kMinPlayerImpactSpeed;
extern const unsigned __int64 kPlayerImpactDeathEnabled;
namespace NRadGame {
unsigned int CR14PlayerPhysics::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec)
{
    if (!enabled)
        return 0;
    CLocalComponentHandle<CR14PlayerNavCS> hplayer(gamespace, actor, kEmptySymbol);
    if (hplayer.ComponentSystem<CR14PlayerNavCS>()->IsDying(hplayer.Component()))
        return 0;
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    const CPhTarget actualplayertarget = DriverBodyTarget();
    CPhTarget playertarget = contact->Body(0);
    CPhTarget othertarget = contact->Body(1);
    if (playertarget != actualplayertarget && othertarget != actualplayertarget)
        return 0;
    if (othertarget == actualplayertarget)
        swap(othertarget, playertarget);
    CPhBody *playerbody = playertarget.ResolveBody();
    CPhBody *otherbody = othertarget.ResolveBody();
    if (!playerbody || !otherbody)
        return 0;
    playerbody->UpdateCachedMassProperties(0, 0, 1);
    otherbody->UpdateCachedMassProperties(0, 0, 1);
    C3Vector colnormal = contact->Normal(0);
    if (colnormal != C3Vector::zero)
        colnormal.Normalize();
    lcol.poc = contact->PointOfCollision();
    lcol.coln = colnormal;
    RAD_ASSERT(playerbody->Mass() >= 0.0f);
    RAD_ASSERT(otherbody->Mass() >= 0.0f);
    lcol.cola.mass = playerbody->Mass();
    lcol.colb.mass = otherbody->Mass();
    lcol.cola.prevvel = playerbody->PrevVelocity();
    lcol.colb.prevvel = otherbody->PrevVelocity();
    lcol.cola.body = playerbody;
    lcol.colb.body = otherbody;
    lcol.staticcol = 0;
    if (!CanMoveBody(*otherbody))
        lcol.staticcol = 1;
    SMeshHit meshhit;
    if (otherbody->StaticMode()) {
        meshhit.phhitresult.phtarget = otherbody->Target();
        C3Vector playerpos = playerbody->PosImmediate();
        C3Vector raydir = lcol.poc - playerpos;
        raydir.Normalize();
        CRay r(playerpos, raydir * 1.01f);
        SBVHHit hit;
        CncaGameSpace::MT *hitgs;
        if (gamespace->StaticRaycast(r, hit, hitgs)) {
            CTransfQ worldtolevel(C3Vector(0.0f));
            if (hitgs)
                hitgs->ComputeWorldToLevel(worldtolevel);
            meshhit.phhitresult.colnml = hit.n * worldtolevel;
            if (meshhit.phhitresult.colnml.SquaredMag() != 0.0f)
                meshhit.phhitresult.colnml.Normalize();
            meshhit.phhitresult.hit = 0;
            meshhit.bvhuserdata = hit.userdata;
            meshhit.gamespace = hitgs ? hitgs->LevelName() : kEmptySymbol;
            meshhit.phhitresult.colpt = (playerpos + raydir * hit.t) * worldtolevel;
        }
    }
    danger = SR14DangerUtils::QueryDanger(meshhit);
    if (danger != 0)
        dangerhit = meshhit;
    collided = 1;
    const C3Vector playervel = hplayer.ComponentSystem<CR14PlayerNavCS>()->Velocity(hplayer.Component());
    const float impactspeed = CMath::Abs(C3Vector::Dot(playervel - otherbody->Velocity(), colnormal));
    const float playervol = playerbody->Volume();
    const float othervol = otherbody->Volume();
    if (kPlayerImpactDeathEnabled && impactspeed > kMinPlayerImpactSpeed) {
        if (lcol.staticcol || othervol > playervol * kMinDynamicVolCompare) {
            highimpact = 1;
            const CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(otherbody);
            CncaGameSpace::MT *othergs = hphysics.GamespaceMT();
            impactgamespace = othergs ? othergs->LevelName() : gamespace->LevelName();
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14PlayerPhysics::CR14PlayerPhysics()
    : sphere(C3Vector::zero, 0.0f), transf(C3Vector(0.0f)), vel(0.0f), colimpulse(0.0f), collcallback(0xffffffffffffffff), simulationvel(0.0f),
      danger((SR14DangerUtils::ER14BioDanger)0), impactgamespace(0xffffffffffffffff), constraintid(0xffffffffffffffff),
      palmconstraintid(0xffffffffffffffff), enabled(0), movementdisabled(0), defaultdrivername(0xffffffffffffffff)
      , prevvelmag(0.0f)
{
}
}
}
namespace NRadEngine { namespace NRadGame {
CR14PlayerPhysics::~CR14PlayerPhysics() {}
}}

namespace NRadEngine {
namespace NRadGame {
static CPhTarget SetupHand(CPhZone *zone, CSymbol64 bname)
{
    C3Vector parts[3];
    parts[0] = C3Vector(0.0f, 0.0f, 0.0f);
    parts[1] = C3Vector(0.01f, 0.0f, 0.0f);
    parts[2] = C3Vector(0.01f, 0.01f, 0.0f);
    CPhId newbodyid = zone->CreateBody();
    CPhBody &body = zone->Body(newbodyid);
    body.SetupTriangle(parts, bname, 1);
    body.BodyData().flags0 = body.BodyData().flags1 = body.BodyData().flags2 = 0;
    body.SetCannotSleep(1);
    body.BodyData().flags0.Set(0x800);
    body.SetExtConstraintsK(1.0f);
    body.BodyData().flags1.Set(0x40);
    body.BodyData().flags2.Set(0x100);
    body.BodyType() = 5;
    body.ColExclude().Flags(0) = 5;
    return body.Target();
}
}
}

namespace NRadEngine {
extern const float kPalmCollWidth;
extern const float kPalmCollDepth;
extern const float kPalmCollLength;
extern const unsigned __int64 kEnablePalmDynamicCollision;
extern const unsigned __int64 kEnablePalmStaticCollision;
namespace NRadGame {
static CPhTarget SetupPalm(CPhZone *zone, CSymbol64 bname)
{
    CPhId newbodyid = zone->CreateBody();
    CPhBody &body = zone->Body(newbodyid);
    body.SetupBox(C3Vector(kPalmCollWidth * -1.0f, kPalmCollDepth * -1.0f, kPalmCollLength * -1.0f), C3Vector(kPalmCollWidth, kPalmCollDepth, kPalmCollLength), kEmptySymbol, 1);
    body.SetAirResistance(0.0f);
    body.BodyData().flags0 = body.BodyData().flags1 = body.BodyData().flags2 = 0;
    body.SetCannotSleep(1);
    body.SetExtConstraintsK(1.0f);
    body.BodyData().flags1.Set(0x40);
    body.BodyData().flags2.Set(0x100);
    body.BodyData().flags2.Set(4);
    body.BodyData().flags2.Set(8);
    body.BodyData().flags1.Set(0x6000000);
    if (kEnablePalmDynamicCollision || kEnablePalmStaticCollision) {
        body.SetMass(100.0f, 0);
        body.SetCollides(1);
        body.SetStaticCollision(kEnablePalmStaticCollision ? 1 : 0);
        body.SetDynamicCollision(kEnablePalmDynamicCollision ? 1 : 0);
        body.SetEdgeCollision(0);
        body.SetTriangleCollision(0);
        body.SetParticleCollision(1);
        body.SetLocallyActive(1, 1);
        body.SetDynamicFriction(0.0f);
        body.SetStaticFriction(0.0f);
        body.SetIntegrates(0);
        body.BodyData().flags1.Set(0x10);
        body.SetShapeMatchingConstraints(1);
        body.SetPriority(0.0f);
        body.BodyType() = 5;
        body.ColExclude().Flags(0) = 5;
    }
    return body.Target();
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnablePalmBody;
namespace NRadGame {
int CR14PlayerPhysics::Initialize(CncaGameSpace::MT *gamespace_, SActor actor_, CSymbol64 defaultdrivername_)
{
    RAD_ASSERT(gamespace_ != nullptr);
    gamespace = gamespace_;
    actor = actor_;
    defaultdrivername = defaultdrivername_;
    kEnablePalmCollision = kEnablePalmBody ? 1 : 0;
    if (static_cast<CR14Game *>(static_cast<CncaGame *>(gamespace->GameMT()))->Multiplayer())
        kEnablePalmCollision = 0;
    CTransformCS *xfcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    CPhysicsCS *phcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    RAD_ASSERT(xfcs != nullptr);
    RAD_ASSERT(phcs != nullptr);
    CEventDB &eventdb = CGlobal<CPhSystem>(nullptr)->EventDB();
    collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14PlayerPhysics, &CR14PlayerPhysics::PhysicsBodyImpactCB>(this));
    collided = 0;
    highimpact = 0;
    hxf.Set(xfcs->GetMT(), xfcs->Component(actor, kEmptySymbol));
    if (!hxf.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playerphysics.cpp", 0x123, RAD_SYM("RAD:DATA ERROR"), "No transform component on the player found");
    phhandle.Set(phcs->GetMT(), phcs->Component(actor, kEmptySymbol));
    if (!phhandle.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playerphysics.cpp", 0x127, RAD_SYM("RAD:DATA ERROR"), "No physics component on the player found");
    phcs->EnableIntegration(phhandle.Component(), 0);
    hr14body.Find(gamespace, actor, kEmptySymbol);
    if (!hr14body.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playerphysics.cpp", 0x12d, RAD_SYM("RAD:DATA ERROR"), "No R14 body component on the player found");
    sphere = phcs->WorldBoundingSphere(phhandle.Component());
    CGlobal<CEngine> engine(nullptr);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    CR14GameplayConstraintSolver &solver = static_cast<CR14Game *>(gamespace->GetST()->Game())->GameplayConstraintSolver();
    SR14ConstraintUtils::SPlayerData &playerdata = solver.playerdata;
    if (zone) {
        playerdata.handbodies[0] = SetupHand(zone, RAD_SYM("leftarmbody"));
        playerdata.handbodies[1] = SetupHand(zone, RAD_SYM("rightarmbody"));
        solver.AddBody(playerdata.handbodies[0].Id(), 0);
        solver.AddBody(playerdata.handbodies[1].Id(), 0);
        if (kEnablePalmCollision) {
            playerdata.palmbodies[0] = SetupPalm(zone, RAD_SYM("leftpalmbody"));
            playerdata.palmbodies[1] = SetupPalm(zone, RAD_SYM("rightpalmbody"));
            solver.AddBody(playerdata.palmbodies[0].Id(), 0);
            solver.AddBody(playerdata.palmbodies[1].Id(), 0);
        }
        CPhTarget playerbodytgt = phhandle.ComponentSystem<CPhysicsCS>()->PrimaryBody(phhandle.Component());
        playerdata.headbody = playerbodytgt;
        solver.AddBody(playerdata.headbody.Id(), 0);
        CPhBody *headbody = playerbodytgt.ResolveBody();
        if (headbody)
            playerdata.mass = headbody->Mass();
    } else {
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playerphysics.cpp", 0x155, RAD_SYM("RAD:DATA ERROR"), "No global physics zone found!");
    }
    handheadcon.handthatmovedheadthisframe = 0xffffffffffffffff;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerPhysics::Finalize() { return 0; }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerPhysics::RemoveReferences() {
    UnregisterConstraint();
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14PlayerPhysics::Shutdown()
{
    CGlobal<CEngine> engine(nullptr);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    CR14GameplayConstraintSolver &solver = static_cast<CR14Game *>(gamespace->GetST()->Game())->GameplayConstraintSolver();
    SR14ConstraintUtils::SPlayerData &playerdata = solver.playerdata;
    solver.RemoveBody(playerdata.handbodies[0].Id());
    solver.RemoveBody(playerdata.handbodies[1].Id());
    zone->DeleteBody(playerdata.handbodies[0].Id());
    zone->DeleteBody(playerdata.handbodies[1].Id());
    if (kEnablePalmCollision) {
        solver.RemoveBody(playerdata.palmbodies[0].Id());
        solver.RemoveBody(playerdata.palmbodies[1].Id());
        zone->DeleteBody(playerdata.palmbodies[0].Id());
        zone->DeleteBody(playerdata.palmbodies[1].Id());
    }
    solver.RemoveBody(playerdata.headbody.Id());
    solver.UnregisterPlayerConstraints();
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(nullptr)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
        collcallback = 0xffffffffffffffff;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerPhysics::OnEnabled()
{
    RAD_ASSERT(phhandle.Valid());
    CPhysicsCS::MT *pcs = phhandle.ComponentSystem<CPhysicsCS>();
    const CTable<CPhTarget> *bodies = pcs->Bodies(phhandle.Component());
    RAD_ASSERT(bodies != 0);
    for (unsigned __int64 i = 0, nbodies = bodies->Used(); i < nbodies; ++i) {
        CPhBody *b = (*bodies)[i].ResolveBody();
        if (b->PrimaryCandidate() && b->Name() != defaultdrivername)
            b->SetLocallyActive(0, 1);
    }
    SwitchToDriver(defaultdrivername);
    enabled = 1;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::OnDisabled() { enabled = 0; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::RegisterConstraint() {
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(gamespace);
    if (constraintid == (unsigned __int64)-1)
        constraintid = solver.RegisterConstraint(this, &CR14PlayerPhysics::Constraint);
    if (constraintid != (unsigned __int64)-1) {
        solver.RegisterConstraintHandHead(constraintid, (EArm)0, SCompactPoolHandle(0u));
        solver.RegisterConstraintHandHead(constraintid, (EArm)1, SCompactPoolHandle(1u));
    } else {
        RAD_ASSERT(false);
    }
    if (kEnablePalmCollision) {
        if (palmconstraintid == (unsigned __int64)-1)
            palmconstraintid = solver.RegisterConstraint(this, &CR14PlayerPhysics::PalmConstraint);
        if (palmconstraintid != (unsigned __int64)-1) {
            solver.RegisterConstraintBodyHand(palmconstraintid, solver.playerdata.palmbodies[0], (EArm)0, SCompactPoolHandle(0u));
            solver.RegisterConstraintBodyHand(palmconstraintid, solver.playerdata.palmbodies[1], (EArm)1, SCompactPoolHandle(1u));
        } else {
            RAD_ASSERT(false);
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerPhysics::UnregisterConstraint()
{
    CR14GameplayConstraintSolver &solver = SR14ConstraintUtils::GetSolverST(gamespace);
    if (constraintid != 0xffffffffffffffff) {
        solver.RegisterConstraintHandHead(constraintid, (EArm)1, 1);
        solver.RegisterConstraintHandHead(constraintid, (EArm)0, 0);
        solver.UnregisterConstraint(constraintid);
        constraintid = 0xffffffffffffffff;
    }
    if (kEnablePalmCollision && palmconstraintid != 0xffffffffffffffff) {
        SR14ConstraintUtils::SPlayerData &playerdata = solver.playerdata;
        solver.UnregisterConstraintBodyHand(palmconstraintid, playerdata.palmbodies[0], (EArm)0, 0);
        solver.UnregisterConstraintBodyHand(palmconstraintid, playerdata.palmbodies[1], (EArm)1, 1);
        solver.UnregisterConstraint(palmconstraintid);
        palmconstraintid = 0xffffffffffffffff;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::Constraint(SR14ConstraintUtils::SConstraintProjectionContext& ctxt)
{
    SR14ConstraintUtils::SPlayerData& pd = *ctxt.playerdata;
    CR14PlayerPhysics* pp = static_cast<CR14PlayerPhysics*>(ctxt.context);
    if (!pp->enabled)
        return;
    if (pd.anchor == SR14ConstraintUtils::eBothArms)
        return;

    SR14ConstraintUtils::CBodyLock playerbody(ctxt.solver, pd.headbody.Id());
    if (playerbody.Asleep())
        return;

    if (ctxt.iter > 0)
    {
        unsigned int headconstraintcontested = SR14ConstraintUtils::SimpleContestedTest(playerbody, pp->handheadcon.lasttargethead, 0.001f);
        if (!ctxt.prepass)
            pd.headcontested = ctxt.playerdata->headcontested || headconstraintcontested;
    }

    playerbody.GoToDynamicFromFixed();
    CTransfQ playerworld = playerbody.Frame(0);
    {
        unsigned short i = ctxt.handle.index;
        SR14ConstraintUtils::CBodyLock handbody(ctxt.solver, pd.handbodies[i].Id());
        unsigned int attached = pd.handflags[i].True(4);
        unsigned int playercanmove = !ctxt.prepass && pd.anchor == i && attached;
        unsigned int handcanmove = !playercanmove;
        if (ctxt.shock)
            SR14ConstraintUtils::ShockPropagation(handbody, playerbody, handcanmove, playercanmove);

        playercanmove &= pd.anchor == i ? 1 : 0;
        if (playercanmove)
        {
            CTransfQ parentworld = handbody.Frame(0);
            CTransfQ targetplayerworld = playerworld;
            playercanmove &= !pp->movementdisabled ? 1 : 0;
            if (playercanmove)
            {
                C3Vector handtoplayer = pd.handtoheadworldvr[i].T();
                targetplayerworld.SetT(parentworld.T() + handtoplayer);
                playerbody.Project(targetplayerworld);
                pp->handheadcon.handthatmovedheadthisframe = i;
            }
        }
        else if (handcanmove)
        {
            C3Vector targethandpos = playerworld.T() - pd.handtoheadworldvr[i].T();
            handbody.Project(CTransfQ(targethandpos, pd.handori[i]));
        }
    }

    playerbody.GoToFixedFromDynamic();
    pp->handheadcon.lasttargethead = playerbody.Frame(1).T();
}
}}

namespace NRadEngine {
extern const unsigned __int64 kDoPalmOnlyInPrePass;
extern const unsigned __int64 kEnablePalmPushBack;
extern const unsigned __int64 kFreezePalmWhenGrabbing;
namespace NRadGame {
void CR14PlayerPhysics::PalmConstraint(SR14ConstraintUtils::SConstraintProjectionContext &ctxt)
{
    CR14PlayerPhysics *pp = static_cast<CR14PlayerPhysics *>(ctxt.context);
    if (!pp->enabled)
        return;
    SR14ConstraintUtils::CBodyLock playerbody(ctxt.solver, ctxt.playerdata->headbody.Id());
    if (playerbody.Asleep())
        return;
    unsigned short i = ctxt.handle.index;
    if (kDoPalmOnlyInPrePass && !ctxt.prepass)
        return;
    SR14ConstraintUtils::CBodyLock handbody(ctxt.solver, ctxt.playerdata->handbodies[i].Id());
    SR14ConstraintUtils::CBodyLock palmbody(ctxt.solver, ctxt.playerdata->palmbodies[i].Id());
    if (kEnablePalmPushBack && ctxt.playerdata->heldbodies[i].Id() == 0xffffffff && ctxt.iter > 0 && !ctxt.prepass) {
        const unsigned int contested = SR14ConstraintUtils::SimpleContestedTest(palmbody, pp->handheadcon.lasttargetpalm[i], 0.001f);
        if (contested)
            ctxt.playerdata->UpdateContested((EArm)i, ctxt.prepass, contested, pp->gamespace);
    }
    palmbody.GoToDynamicFromFixed();
    CTransfQ handtrans = handbody.Frame(0);
    CR14BodyCS::MT *r14bodycs = pp->hr14body.ComponentSystem<CR14BodyCS>();
    SCompactPoolHandle r14bodycomp = pp->hr14body.Component();
    CQuaternion orioffset;
    C3Vector posoffset(0.0f);
    r14bodycs->ControllerToHandJointOffset(r14bodycomp, (EArm)i, posoffset, orioffset);
    posoffset.z += 0.05f;
    if (kEnablePalmPushBack && ctxt.playerdata->heldbodies[i].Id() == 0xffffffff && ctxt.iter > 0 && ctxt.playerdata->anchor == i && !ctxt.prepass) {
        CTransfQ palmtrans = palmbody.Frame(0);
        palmtrans.SetR(ctxt.playerdata->handori[i] * orioffset);
        const CQuaternion handori = palmtrans.R() * orioffset.Inverse();
        const C3Vector handpos = palmtrans.T() - posoffset * handori;
        handbody.Project(CTransfQ(handpos, handori));
    } else if (!kFreezePalmWhenGrabbing || ctxt.playerdata->heldbodies[i].Id() == 0xffffffff) {
        C3Vector palmpos = handtrans.T();
        CQuaternion palmori = ctxt.playerdata->handori[i];
        palmpos += posoffset * palmori;
        palmori *= orioffset;
        palmbody.Project(CTransfQ(palmpos, palmori));
    }
    palmbody.GoToFixedFromDynamic();
    pp->handheadcon.lasttargetpalm[i] = palmbody.Frame(1).T();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerPhysics::Update(float dt, const CTransfQ &head, const CTransfQ &left, const CTransfQ &right)
{
    RAD_ASSERT(hxf.Valid());
    const C3Vector oldpos = transf.T();
    const C3Vector newpos = oldpos + vel * dt;
    transf.SetT(newpos);
    collided = 0;
    highimpact = 0;
    CTransformCS *xfcs = hxf.ComponentSystem<CTransformCS>()->GetST();
    const CTransfQ worldtoparent = xfcs->ComputeWorldToParentTransfQ(hxf.Component());
    xfcs->SetLocalTransform(hxf.Component(), CTransfQ::Combine(transf, worldtoparent));
    handheadcon.handthatmovedheadthisframe = 0xffffffffffffffff;
    CGlobal<CEngine> engine(nullptr);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    if (zone) {
        zone->MTLock();
        SR14ConstraintUtils::SPlayerData &playerdata = static_cast<CR14Game *>(gamespace->UnsafeGetST()->Game())->GameplayConstraintSolver().playerdata;
        playerdata.handtoheadworldvr[0] = CTransfQ(head.T() - left.T());
        playerdata.handtoheadworldvr[1] = CTransfQ(head.T() - right.T());
        for (unsigned short i = 0; i < 2; ++i) {
            CPhBody &handbody = zone->Body(playerdata.handbodies[i].Id());
            const C3Vector targethand = newpos - playerdata.handtoheadworldvr[i].T();
            SR14ConstraintUtils::ShapeMatch(CTransfQ(C3Vector(0.0f)), CTransfQ(targethand), &handbody);
            playerdata.handori[i] = i == 0 ? left.R() : right.R();
            if (warped) {
                handbody.SetWarped(1, 0);
                if (kEnablePalmCollision) {
                    CPhBody &palmbody = zone->Body(playerdata.palmbodies[i].Id());
                    palmbody.SetWarped(1, 0);
                }
            }
            if (kEnablePalmCollision && playerdata.heldbodies[i] != CPhTarget()) {
                const CPhBody *heldbody = playerdata.heldbodies[i].ResolveBody();
                if (heldbody && heldbody->StaticMultibody()) {
                    unsigned short ssb = 0xffff;
                    CPhSamplePoint attachsample;
                    CLocalComponentHandle<CR14PlayerNavCS> hplayer(gamespace, actor, kEmptySymbol);
                    if (hplayer.Valid()) {
                        CR14PlayerNavCS::MT *playernavcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
                        SCompactPoolHandle hplayernavpool = hplayer.Component();
                        attachsample = playernavcs->HeldGrabAttachInfo(hplayernavpool, (EArm)i).samplept;
                    }
                    switch (attachsample.type) {
                    case CPhSamplePoint::eParticle:
                        ssb = heldbody->StaticMultibodyParticle(attachsample.feature);
                        break;
                    case CPhSamplePoint::eTriangle:
                        ssb = heldbody->StaticMultibodyTriangle(attachsample.feature);
                        break;
                    case CPhSamplePoint::eEdge:
                        ssb = heldbody->StaticMultibodyEdge(attachsample.feature);
                        break;
                    }
                    if (ssb != 0xffff) {
                        zone->AddUniqueRecoverableExclusionRecord(playerdata.heldbodies[i], playerdata.palmbodies[0], 0.0f, ssb);
                        zone->AddUniqueRecoverableExclusionRecord(playerdata.heldbodies[i], playerdata.palmbodies[1], 0.0f, ssb);
                    }
                } else {
                    zone->AddUniqueRecoverableExclusionRecord(playerdata.heldbodies[i], playerdata.palmbodies[0], 0.0f, 0xffff);
                    zone->AddUniqueRecoverableExclusionRecord(playerdata.heldbodies[i], playerdata.palmbodies[1], 0.0f, 0xffff);
                }
            }
        }
        zone->MTUnlock();
    }
    prevvelmag = Velocity().Mag();
}
}
}

namespace NRadEngine {
extern const float kCollParallelRestitution;
extern const float kCollRestitution;
extern const float kMinPlayerImpactSpeed;
namespace NRadGame {
void CR14PlayerPhysics::UpdateAfterPhysics(const C3Vector &headtoplayer, const C3Vector &playerposbeforephysics, float idt)
{
    if (warped) {
        vel = C3Vector::zero;
        warped = 0;
        return;
    }
    if (!collided) {
        CPhTarget bodytgt_ = phhandle.ComponentSystem<CPhysicsCS>()->PrimaryBody(phhandle.Component());
        CPhBody *body_ = bodytgt_.ResolveBody();
        if (body_)
            simulationvel = (body_->PosImmediate() + headtoplayer - playerposbeforephysics) * idt;
        return;
    }
    RAD_ASSERT(lcol.cola.body != nullptr);
    RAD_ASSERT(lcol.colb.body != nullptr);
    const float restitution = kCollRestitution;
    const float parallel = kCollParallelRestitution;
    const C3Vector poldveln = C3Vector::ProjectionOnVector(lcol.cola.prevvel, lcol.coln);
    const C3Vector ooldvelp = C3Vector::ProjectionOnVector(lcol.colb.prevvel, lcol.coln);
    const C3Vector poldvelp = lcol.cola.prevvel - poldveln;
    const C3Vector ooldveln = lcol.colb.prevvel - ooldvelp;
    const float pmass = lcol.cola.mass;
    const float omass = lcol.colb.mass;
    if (!lcol.staticcol) {
        C3Vector newvel = ((ooldveln - poldveln) * (restitution * omass) + poldveln * pmass + ooldveln * omass) / (pmass + omass);
        C3Vector ovel = ((poldveln - ooldveln) * (restitution * pmass) + poldveln * pmass + ooldveln * omass) / (pmass + omass);
        newvel += poldvelp * parallel;
        ovel += ooldveln * parallel;
        const C3Vector oimp = ovel * omass;
        lcol.colb.body->ClearVelocity();
        lcol.colb.body->ApplyRigidImpulse(lcol.poc, oimp);
        vel = lcol.cola.body->Velocity();
        PH_VALIDATE(vel);
    } else {
        const C3Vector relvel = lcol.cola.prevvel - lcol.colb.prevvel;
        const C3Vector relveln = lcol.coln * C3Vector::Dot(lcol.coln, relvel);
        const C3Vector relvelp = relvel - relveln;
        const C3Vector newrelvel = relveln * restitution * -1.0f + relvelp * parallel;
        vel = lcol.colb.prevvel + newrelvel;
        if (vel.Mag() > prevvelmag)
            vel = vel.Normalized() * prevvelmag;
        lcol.cola.body->SetVelocity(vel, 0);
        const float impactspeed = relveln.Mag();
        if (impactspeed > kMinPlayerImpactSpeed)
            highimpact = 1;
    }
    danger = (SR14DangerUtils::ER14BioDanger)0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerPhysics::SaveLoad(CGameSaveStream &s) {
    s.Copy(transf);
    s.Copy(vel);
    s.Copy(colimpulse);
    s.Copy(collided);
    s.Copy(collslowdownactive);
    s.Copy(lcol);
    s.Copy(danger);
    s.Copy(movementdisabled);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerPhysics::Position() const { return transf.t; }
}}

::NRadEngine::C3Vector NRadEngine::NRadGame::CR14PlayerPhysics::Velocity() const { return vel; }

::NRadEngine::C3Vector NRadEngine::NRadGame::CR14PlayerPhysics::SimulationVelocity() const { return simulationvel; }

unsigned int NRadEngine::NRadGame::CR14PlayerPhysics::Collided() const { return collided; }

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerPhysics::LastCollisionStatic() const { return lcol.staticcol; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerPhysics::CollidedHighImpact() const
{
    return highimpact;
}

CSymbol64 CR14PlayerPhysics::HighImpactGamespace() const
{
    return impactgamespace;
}
}}
const ::NRadEngine::CSphere & NRadEngine::NRadGame::CR14PlayerPhysics::BoundingSphere() const { return sphere; }

void NRadEngine::NRadGame::CR14PlayerPhysics::SetPosition(const ::NRadEngine::C3Vector &a0) { transf.SetT(a0); }

void NRadEngine::NRadGame::CR14PlayerPhysics::SetRotation(const ::NRadEngine::CQuaternion &a0) { transf.SetR(a0); }

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::SetVelocity(const C3Vector &vel_) { vel = vel_; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::SyncToPhysicsSystem() { transf.SetT(hxf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(hxf.Component()).T()); }
}}

namespace NRadEngine { namespace NRadGame {
CPhTarget CR14PlayerPhysics::DriverBodyTarget() const
{
    RAD_ASSERT(phhandle.Valid());
    return phhandle.ComponentSystem<CPhysicsCS>()->PrimaryBody(phhandle.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerPhysics::IntersectDynamicBody(CRay r, SDynRayQueryResults &hitresult) const { return gamespace->IntersectDynamicBody(r, hitresult, CFlagsT<unsigned int, 1>(0xb), CPhId(), 0); }
}}

namespace NRadEngine {
typedef unsigned int uint32;
namespace NRadGame {
void CR14PlayerPhysics::SwitchToDriver(CSymbol64 drivername)
{
    RAD_ASSERT(phhandle.Valid());
    CPhysicsCS::MT *pcs = phhandle.ComponentSystem<CPhysicsCS>();
    auto cb = [this, pcs]() {
        CR14Game *game = static_cast<CR14Game *>(gamespace->GetST()->Game());
        CR14GameplayConstraintSolver &solver = game->GameplayConstraintSolver();
        SR14ConstraintUtils::SPlayerData &playerdata = solver.playerdata;

        if (playerdata.headbody.Id() != (NRadEngine::uint32(-1)))
            solver.RemoveBody(playerdata.headbody.Id());
        playerdata.headbody = pcs->PrimaryBody(phhandle.Component());
        solver.AddBody(playerdata.headbody.Id(), false);

        if (const CPhBody *headbody = playerdata.headbody.ResolveBody())
            playerdata.mass = headbody->Mass();
    };
    pcs->DeferredSetPrimaryBody(phhandle.Component(), drivername, cb);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerPhysics::Translate(const C3Vector &offset) { transf.t += offset; }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerPhysics::Teleport(const CTransfQ &worldxf)
{
    transf = worldxf;
    highimpact = 0;
    warped = 1;
    const CR14GameplayConstraintSolver &solver = static_cast<const CR14Game *>(gamespace->UnsafeGetST()->Game())->GameplayConstraintSolver();
    const SR14ConstraintUtils::SPlayerData &playerdata = solver.playerdata;
    for (unsigned __int64 i = 0; i < 2; ++i) {
        CPhBody &body = solver.zone->Body(playerdata.handbodies[i].Id());
        body.SetPosImmediate(worldxf.T() - playerdata.handtoheadworldvr[i].T(), 1, 1, 1);
        if (kEnablePalmCollision) {
            CPhBody &palmbody = solver.zone->Body(playerdata.palmbodies[i].Id());
            palmbody.SetPosImmediate(worldxf.T(), 1, 1, 1);
        }
    }
}
}
}
