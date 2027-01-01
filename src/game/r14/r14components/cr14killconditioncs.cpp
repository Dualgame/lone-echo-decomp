#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14killconditioncs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "essentials/csymbol64.h"
#include "physics/cphbody.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "numerics/ctransf.h"
#include "nodes/ccameranode.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/phevents.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "components/ctransformcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
#include "physics/cphsystem.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14KillConditionCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(levelpos);
    s.Copy(respawning);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14KillConditionCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec)
{
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    for (unsigned __int64 i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14KillConditionCI &ci = components.entries[i];
        const SR14KillConditionCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (!cd.CheckCreep() || !ci.hphysics.Valid())
            continue;
        CPhTarget primarytarget = ci.hphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(ci.hphysics.Component());
        CPhTarget actualtarget = contact->Body(0);
        CPhTarget othertarget = contact->Body(1);
        if (actualtarget != primarytarget && othertarget != primarytarget)
            continue;
        if (othertarget == primarytarget)
            swap(othertarget, actualtarget);
        CPhBody *primarybody = actualtarget.ResolveBody();
        CPhBody *otherbody = othertarget.ResolveBody();
        if (!primarybody || !otherbody)
            continue;
        if (otherbody->StaticMode()) {
            SMeshHit meshhit;
            if (!ci.htransform.Valid())
                continue;
            C3Vector pos = ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.htransform.Component()).T();
            const C3Vector &poc = contact->PointOfCollision();
            C3Vector raydir = poc - pos;
            raydir.Normalize();
            CRay r(pos, raydir * 1.00999999f);
            SBVHHit hit;
            CncaGameSpace::MT *hitgs;
            if (gamespace->StaticRaycast(r, hit, hitgs)) {
                meshhit.phhitresult.colnml = hit.n;
                if (meshhit.phhitresult.colnml.SquaredMag() != 0.0f)
                    meshhit.phhitresult.colnml.Normalize();
                meshhit.phhitresult.hit = 0;
                meshhit.bvhuserdata = hit.userdata;
                meshhit.gamespace = hitgs ? hitgs->LevelName() : kEmptySymbol;
                meshhit.phhitresult.colpt = pos + raydir * hit.t;
            }
            if (SR14DangerUtils::ActiveDanger(SR14DangerUtils::QueryDanger(meshhit)))
                PerformActions(ci);
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14KillConditionCS::InitR14KillConditionCI(SR14KillConditionCI &ci, const SR14KillConditionCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.respawning = 0;
    const SActor actor = compid.actor;
    ci.hself.Set(GetMT(), hcomp);
    ci.htransform.Find(GameSpaceMT(), actor, kEmptySymbol);
    ci.hrespawn.Find(GameSpaceMT(), actor, CRxRespawnCS::Identity_());
    ci.hplug.Find(GameSpaceMT(), actor, kEmptySymbol);
    ci.hhealth.Find(GameSpaceMT(), actor, kEmptySymbol);
    ci.hphysics.Find(GameSpaceMT(), actor, kEmptySymbol);
    ci.conditionsrequired = 0;
    if (data.flags.True(8))
        ci.conditionsrequired = 1;
    if (data.flags.True(0x10))
        ++ci.conditionsrequired;
    if (data.flags.True(0x40))
        ++ci.conditionsrequired;
    if (data.flags.True(0x20))
        ++ci.conditionsrequired;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillConditionCS::IsSocketed(const SR14KillConditionCI &ci) const
{
    return ci.hplug.Valid() && ci.hplug.ComponentSystem<CR14SocketPlugCS>()->Linked(ci.hplug.Component());
}
}}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14KillConditionCS::IsHeld(const SR14KillConditionCI &ci) const
{
    const CComponentHandle<CR14PlayerNavCS> *h = &hplayer;
    const CR14PlayerNavCS::MT *playercs = h->ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = h->comp;
    if (h->transerable) {
        const CR14PlayerNavCS::MT *current = h->ComponentSystem<CR14PlayerNavCS>();
        if (current) {
            SActorGUID guid = h->game->CurrentActorGUID(SActorGUID(h->gamespace, h->actor));
            hplayernavpool = current->Component(guid.actor, h->compname);
        }
    }
    if (!ci.hphysics.Valid())
        return 0;
    const CPhBody *lbody = playercs->GetBodyHandIsHoldingOnto(hplayernavpool, eLeftArm);
    const CPhBody *rbody = playercs->GetBodyHandIsHoldingOnto(hplayernavpool, eRightArm);
    const CPhBody *body = ci.hphysics.compsys->PrimaryBody(ci.hphysics.comp).ResolveBody();
    return body == lbody || body == rbody;
}

}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillConditionCS::BeyondPlayerDist(const SR14KillConditionCI &ci) const {
    const SR14KillConditionCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!data.flags.True(8))
        return 0;
    const CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    C3Vector levelpos = playercs->FinalTransform(hplayer.Component()).T() * ci.worldtolevel;
    float distsqd = (levelpos - ci.levelpos).SquaredMag();
    return distsqd > data.mindistfromplayer * data.mindistfromplayer;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillConditionCS::BeyondSpawnDist(const SR14KillConditionCI &ci) const {
    const SR14KillConditionCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!data.flags.True(0x10))
        return 0;
    const CRxRespawnCS *respawncs = ci.hrespawn.compsys;
    if (!respawncs)
        return 0;
    CTransfQ levelxf(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(levelxf);
    CTransfQ spawnxf(respawncs->LastRespawnWorldSpace(ci.hrespawn.Component()), CQuaternion(), 1.0f);
    levelxf.Prepend(spawnxf);
    float distsqd = (levelxf.T() - ci.levelpos).SquaredMag();
    return distsqd > data.mindistfromspawn * data.mindistfromspawn;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillConditionCS::ActorDead(const SR14KillConditionCI &ci) const
{
    return ci.hhealth.Valid() && ci.hhealth.ComponentSystem<CRxHealthCS>()->IsDead(ci.hhealth.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillConditionCS::IsCrushed(const SR14KillConditionCI &ci) const
{
    const SR14KillConditionCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (!cd.CheckCrush())
        return 0;
    const CPhysicsCS::MT *physicscs = ci.hphysics.ComponentSystem<CPhysicsCS>();
    const CPhBody *body = physicscs ? physicscs->PrimaryBody(ci.hphysics.Component()).ResolveBody() : nullptr;
    return body && CMath::Abs(body->StrainVolumetric()) > cd.minstrain;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14KillConditionCS::PerformActions(SR14KillConditionCI &ci) const {
    const SR14KillConditionCD::SProperties &data = (*datatable)[ci.dataidx];
    if (data.flags.True(4) && ci.hrespawn.Valid()) {
        ci.respawning = ci.hrespawn.ComponentSystem<CRxRespawnCS>()->Respawn(ci.hrespawn.Component(), 0);
    } else if (data.flags.True(2)) {
        gamespace->DeferredDisableActor(SActor(data.lookup.actorid));
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' has met kill conditions but has no actions specified.", data.lookup.actornodeid.String(), data.lookup.name.String()); } while (0);
    }
}
}}

namespace NRadEngine {
NRadEngine::NRadGame::CR14KillConditionCS::CR14KillConditionCS(const NRadEngine::CComponentSystemInit &init)
    : NRadEngine::CComponentSystem(init), datatable(nullptr), components(), hplayer(), collcallback(0xffffffffffffffffull) {}
}

namespace NRadEngine { namespace NRadGame {
CR14KillConditionCS::~CR14KillConditionCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14KillConditionCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14KillConditionCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14KillConditionCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    components.Initialize(datatable->Used(), *mspace);
    hplayer.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hplayer.Valid()) {
        RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14KillConditionCS::InitR14KillConditionCI, 0));
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14KillConditionCS, &CR14KillConditionCS::PhysicsBodyImpactCB>(this));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14KillConditionCS::Shutdown() {
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
        collcallback = 0xffffffffffffffff;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14KillConditionCS::Update()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14KillConditionCI &ci = components.entries[i];
        if (ci.respawning)
            continue;
        if (ActorDead(ci))
            PerformActions(ci);
        ci.conditionsmet = 0;
        if (IsCrushed(ci))
            ++ci.conditionsmet;
        if (!IsHeld(ci) && !IsSocketed(ci)) {
            const CTransformCS::MT *transformcs = ci.htransform.ComponentSystem<CTransformCS>();
            if (!transformcs)
                continue;
            ci.levelpos = transformcs->ComputeLocalToLevelTransfQ(ci.htransform.Component()).T();
            ci.worldtolevel = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
            gamespace->ComputeWorldToLevel(ci.worldtolevel);
            if (BeyondPlayerDist(ci))
                ++ci.conditionsmet;
            if (BeyondSpawnDist(ci))
                ++ci.conditionsmet;
        }
        if (ci.conditionsmet >= ci.conditionsrequired)
            PerformActions(ci);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14KillConditionCS::Teleport(SCompactPoolHandle h, const CTransfQ &) { components.Get(h).respawning = 0; }
}
}
