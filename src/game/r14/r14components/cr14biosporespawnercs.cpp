#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "components/ccomponentsystem.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "nodes/ccameranode.h"

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/threading/cfiber.h"

namespace NRadEngine { namespace NRadGame {
int SR14BioSporeSpawnerCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle h) {
    s.Copy(localpos);
    s.Copy(localdir);
    s.Copy(numspawned);
    unsigned int numactive_ = numactive;
    s.Copy(numactive_);
    if (s.Loading())
        numactive = numactive_;
    s.Copy(currentmax);
    s.Copy(spawntimer);
    return 0;
}
}}

namespace NRadEngine {
int NRadGame::CR14BioSporeSpawnerCS::InitBioSporeSpawnerCI(NRadGame::SR14BioSporeSpawnerCI &ci, const NRadGame::SR14BioSporeSpawnerCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    CLocalComponentHandle<CTransformCS> htransform(gamespace, compid.actor, kEmptySymbol);
    if (htransform.Valid()) {
        CTransformCS::MT *transforms = htransform.ComponentSystem<CTransformCS>();
        CTransfQS localtf(transforms->LocalTransform(htransform.Component()));
        ci.localpos = localtf.T();
        ci.localdir = localtf.Q().LeftMultUnitY();
    }
    ResetSpawner(comphandle);
    if (cd.DefaultActive())
        StartSpawner(comphandle);
    ci.followjointindex = 0xffffffff;
    if (cd.VolumeFollowsActor()) {
        if (cd.followjoint == kEmptySymbol) {
            ci.hfollowtransform.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
            if (!ci.hfollowtransform.Valid())
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporespawnercs.cpp", 0x59, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize BioSporeSpawnerCS because '%s' / '%s' couldn't find follow actor '%s's ncaTransform.", cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.followactor.NodeID().String());
        } else {
            ci.hfollowmodel.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
            if (!ci.hfollowmodel.Valid())
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporespawnercs.cpp", 0x62, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize BioSporeSpawnerCS because '%s' / '%s' couldn't find follow actor '%s's model.", cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.followactor.NodeID().String());
            CModelCS::MT *models = ci.hfollowmodel.ComponentSystem<CModelCS>();
            SCompactPoolHandle modelhandle = ci.hfollowmodel.Component();
            ci.followjointindex = models->JointIndex(modelhandle, cd.followjoint);
            if (ci.followjointindex == 0xffffffff)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporespawnercs.cpp", 0x6c, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize BioSporeSpawnerCS because '%s' / '%s' couldn't find joint '%s' on follow actor '%s's model.", cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.followjoint.String(), cd.followactor.NodeID().String());
        }
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeSpawnerCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeSpawnerCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
void NRadGame::CR14BioSporeSpawnerCS::QueueSpawn(SCompactPoolHandle hcomponent, unsigned int count) {
    if (spawnqueue.Empty())
        gamespace->RegisterExclusiveUpdate(this, static_cast<void (CComponentSystem::*)()>(&CR14BioSporeSpawnerCS::ExclusiveUpdateSpawning), (EExclusiveUpdatePriority)0);
    components.Get(hcomponent).numqueued += count;
    spawnqueue.Grow(hcomponent);
}
}

namespace NRadEngine {
void NRadGame::CR14BioSporeSpawnerCS::Spawn(SCompactPoolHandle hspawner) {
    NRadGame::SR14BioSporeSpawnerCI &ci = components.Get(hspawner);
    const NRadGame::SR14BioSporeSpawnerCD::SProperties &cd = (*datatable)[ci.dataidx];
    CSymbol64 nodeid = cd.biosporeactor.NodeID();
    CncaGameSpace *stgs = gamespace->GetST();
    CncaGameSpace *gs = stgs;
    SActor actor((unsigned short)0xffff);
    if (!stgs->PooledActor(nodeid, gs, actor)) {
        RAD_ASSERT(0);
        return;
    }
    NRadGame::CR14BioSporeCS *biospores = gs->FindComponentSystem<NRadGame::CR14BioSporeCS>();
    if (biospores == 0) {
        RAD_ASSERT(0);
        return;
    }
    if (!gs->AvailablePooledActors(nodeid))
        biospores->DestroyOldest(1);
    SActorGUID actorguid = gs->AllocatePooledActor(nodeid);
    actor = actorguid.actor;
    if (!actor.Valid()) {
        RAD_ASSERT(0);
        return;
    }
    SCompactPoolHandle sporeci = biospores->Component(actor, kEmptySymbol);
    if (!biospores->IsComponentValid(sporeci)) {
        RAD_ASSERT(0);
        return;
    }
    CComponentHandle<NRadGame::CR14BioSporeSpawnerCS> hspawnercomp;
    hspawnercomp.Set(GetMT(), hspawner);
    biospores->SetSpawner(sporeci, hspawnercomp);
    CTransformCS *transforms = gs->FindComponentSystem<CTransformCS>();
    if (transforms == 0) {
        RAD_ASSERT(0);
        return;
    }
    SCompactPoolHandle xfci = transforms->Component(actor, kEmptySymbol);
    if (!transforms->IsComponentValid(xfci)) {
        RAD_ASSERT(0);
        return;
    }
    CThreadData<CRandom, 0> randy;
    C3Vector offset = randy->C3Vector_(3.14159274f);
    offset = offset * (0.45f - biospores->BodyRadius(sporeci));
    unsigned __int64 spawnvolused = cd.spawnvolumes.Used();
    C3Vector pos(0.0f);
    if (spawnvolused > 0) {
        COBB volume = cd.spawnvolumes[randy->uint16_() % spawnvolused];
        if (cd.VolumeFollowsActor()) {
            C3Vector halfdims = volume.HalfDims();
            volume = COBB(CBox(-halfdims, halfdims), ci.parentleveltf);
        }
        pos = volume.Center();
        pos += (C3Vector(randy->real_(), randy->real_(), randy->real_()) * volume.HalfDims() * 2.0f - volume.HalfDims()) * volume.Orientation();
    } else {
        pos = ci.localpos + offset;
    }
    gs->LocalTeleport(actor, pos);
    C3Vector rv(true);
    if (cd.UseOutwardExplosion()) {
        rv = offset.Normalized();
    } else {
        C3Vector spawnerdir = ci.localdir;
        C3Vector tiltdir = spawnerdir.Cross(C3Vector::unity);
        if (tiltdir.SquaredMag() < 1.1920929e-07f)
            tiltdir = spawnerdir.Cross(C3Vector::unitx);
        tiltdir.Normalize();
        float spreadangle = cd.maxangle * randy->real_();
        spreadangle = CMath::Max(spreadangle, cd.minangle);
        CQuaternion tilt = CQuaternion::QFromAngleAxis(spreadangle, tiltdir);
        CQuaternion roll = CQuaternion::QFromAngleAxis(randy->real_() * 6.28318548f, spawnerdir);
        rv = spawnerdir * tilt * roll;
    }
    float speed = CMath::Lerp(randy->real_(), cd.minspeed, cd.maxspeed);
    rv = rv * speed;
    float angularspeed = randy->real_() * (cd.maxangularspeed - cd.minangularspeed) + cd.minangularspeed;
    biospores->DeferredSetLocalVelocity(sporeci, rv);
    biospores->DeferredSetLocalAngularVelocity(sporeci, CThreadData<CRandom, 0>::Instance()->C3Vector_(3.14159274f).Normalized(), angularspeed);
    biospores->DeferredSetDamage(sporeci, cd.damage);
    ++ci.numspawned;
    CSysThread::AtomicIncrementVariable32(&ci.numactive);
    RAD_ASSERT((unsigned int)ci.numactive <= cd.maxactive);
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeSpawnerCS::ExclusiveUpdateSpawning() {
    for (unsigned __int64 i = 0; i < spawnqueue.Used(); ++i)
    {
        NRadGame::SR14BioSporeSpawnerCI &ci = components.Get(spawnqueue[i]);
        const NRadGame::SR14BioSporeSpawnerCD::SProperties &data = (*datatable)[ci.dataidx];
        if (data.UseOutwardExplosion())
        {
            while (ci.numqueued > 0)
            {
                Spawn(spawnqueue[i]);
                ci.numqueued--;
            }
        }
        else
        {
            Spawn(spawnqueue[i]);
            ci.numqueued--;
        }
    }
    spawnqueue.RemoveAll();
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14BioSporeSpawnerCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14BioSporeSpawnerCS::InitBioSporeSpawnerCI, 0);
    if (erval != 0)
        return erval;
    spawnqueue.Setup(CMemParmsT<unsigned __int64>(components.numitems, 0, mspace));
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BioSporeSpawnerCS::Finalize()
{
    int erval = CComponentSystem::Finalize();
    if (erval != 0)
        return erval;
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14BioSporeSpawnerCI &ci = components.entries[compidx];
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(compidx);
        if ((*datatable)[ci.dataidx].flags.True(4)) {
            unsigned __int64 tospawn = (ci.currentmax / 5ull) * 5;
            while (ci.numspawned < tospawn) {
                for (unsigned __int64 i = 0; i < 5; ++i)
                    Spawn(hpool);
                CFiber::Suspend(0);
            }
            unsigned __int64 remainder = ci.currentmax - tospawn;
            for (unsigned __int64 i = 0; i < remainder; ++i)
                Spawn(hpool);
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeSpawnerCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
void NRadGame::CR14BioSporeSpawnerCS::Update() {
    float dt = GameSpaceClock()->TimeDelta();
    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(worldtolevel);
    for (unsigned __int64 i = 0; i < components.numitems; ++i) {
        NRadGame::SR14BioSporeSpawnerCI &ci = components.entries[i];
        NRadGame::SR14BioSporeSpawnerCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.VolumeFollowsActor()) {
            if (ci.hfollowmodel.Valid()) {
                ci.parentleveltf = ci.hfollowmodel.ComponentSystem<CModelCS>()->ComputeJointToWorldTransfQ(ci.hfollowmodel.Component(), ci.followjointindex);
            } else {
                ci.parentleveltf = ci.hfollowtransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.hfollowtransform.Component());
            }
        }
        ci.parentleveltf.SetS(1.0f);
        ci.parentleveltf.Append(worldtolevel);
    }
    for (__int64 i = components.numenabled - 1; i >= 0; --i) {
        NRadGame::SR14BioSporeSpawnerCI &ci = components.entries[i];
        NRadGame::SR14BioSporeSpawnerCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.UseOutwardExplosion()) {
            QueueSpawn(components.HandleFromCompactIndex(i), ci.currentmax - ci.numspawned);
        } else if (ci.numspawned + ci.numqueued < ci.currentmax) {
            ci.spawntimer -= dt;
            RAD_ASSERT(uint32_(ci.numactive) <= cd.maxactive);
            unsigned int canspawn = ci.spawntimer <= 0.0f && uint32_(ci.numactive) < cd.maxactive;
            if (canspawn) {
                QueueSpawn(components.HandleFromCompactIndex(i), 1);
                ci.spawntimer = CMath::Lerp(CThreadData<CRandom, 0>::Instance()->real_(), cd.minspawndelay, cd.maxspawndelay);
            }
        } else {
            StopSpawner(components.HandleFromCompactIndex(i));
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
const SR14BioSporeSpawnerCD::SProperties &CR14BioSporeSpawnerCS::SpawnerData(SCompactPoolHandle hcomponent) const { return (*datatable)[components.Get(hcomponent).dataidx]; }
void CR14BioSporeSpawnerCS::OnBioSporeDestroyed(SCompactPoolHandle hcomponent) {
    if (components.IsValidHandle(hcomponent)) {
        SR14BioSporeSpawnerCI &ci = components.Get(hcomponent);
        const SR14BioSporeSpawnerCD::SProperties &cd = (*datatable)[ci.dataidx];
        CSysThread::AtomicDecrementVariable32(&ci.numactive);
        RAD_ASSERT(uint32_(ci.numactive) < cd.maxactive);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BioSporeSpawnerCS::StartSpawner(SCompactPoolHandle hcomponent)
{
    SR14BioSporeSpawnerCI &comp = components.Get(hcomponent);
    if (comp.currentmax - comp.numspawned > 0)
        components.Enable(hcomponent, 1);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeSpawnerCS::ResetSpawner(SCompactPoolHandle hcomponent) {
    auto *pool = &components;
    SR14BioSporeSpawnerCI &comp = pool->Get(hcomponent);
    const SR14BioSporeSpawnerCD::SProperties &data = (*datatable)[comp.dataidx];
    comp.numspawned = 0;
    comp.numactive = 0;
    comp.currentmax = data.maxspawned;
    comp.spawntimer = 0.0f;
    unsigned short entryidx = pool->GetEntryIndex(hcomponent);
    pool->disabled[entryidx].Set(1);
    if (!pool->disabled[entryidx].False(0xff)) {
        if (entryidx < pool->numenabled) {
            pool->SwapEntry(entryidx, pool->numenabled - 1);
            pool->numenabled += (unsigned short)-1;
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BioSporeSpawnerCS::RestartSpawner(SCompactPoolHandle hcomponent)
{
    SR14BioSporeSpawnerCI &comp = components.Get(hcomponent);
    comp.currentmax += (*datatable)[comp.dataidx].maxspawned;
    StartSpawner(hcomponent);
}
}
}
