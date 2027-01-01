#include "game/r14/r14components/cr14killvolcs.h"
#include "containers/ccompactpool.h"
#include "components/ceventcs.h"
#include "components/cphysicscs.h"
#include "events/cevent.h"
#include "nodes/ccameranode.h"
#include "game/cgamesavestream.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
namespace NRadGame {

int CR14KillVolCS::SaveLoadInternal(CGameSaveStream &s)
{
    int erval = CEventCS::SaveLoadInternal(s);
    if (erval)
        return erval;
    unsigned __int64 used = targettables.iused;
    unsigned __int64 curused = used;
    s.Copy(used);
    for (unsigned __int64 i = 0; i < used && i < curused; ++i)
        s.CopyTable(targettables[i]);
    for (; curused < used; ++curused)
        s.SkipTable(targettables[curused]);
    return 0;
}

}
}

namespace NRadEngine {
namespace NRadGame {
CTable<SActorGUID> &CR14KillVolCS::Targets(unsigned __int64 idx) const
{
    return targettables[idx];
}

void CR14KillVolCS::AddTarget(SCompactPoolHandle hpool, CComponentHandle<CPhysicsCS> target)
{
    SEventCI &ci = components.Get(hpool);
    CTable<SActorGUID> &targets = Targets(ci.dataidx);
    if (!targets.Full()) {
        const SActorGUID guid(target.GamespaceMT()->LevelName(), target.Actor());
        unsigned __int64 at = (unsigned __int64)-1;
        if (!targets.BinarySearch(guid, at))
            targets.Insert(at, guid, 1);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14KillVolCS::RemoveTarget(SCompactPoolHandle hpool, CComponentHandle<CPhysicsCS> target)
{
    SEventCI &ci = components.Get(hpool);
    CTable<SActorGUID> &targets = Targets(ci.dataidx);
    const SActorGUID guid(target.GamespaceMT()->LevelName(), target.Actor());
    unsigned __int64 at = (unsigned __int64)-1;
    if (targets.BinarySearch(guid, at))
        targets.Remove(at, 1);
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14KillVolCS::CR14KillVolCS(const CComponentSystemInit &init)
    : CEventCS(init), killdatatable(nullptr), targettables(), killdisabled() {}
}}

namespace NRadEngine { namespace NRadGame {
void CR14KillVolCS::SetData(const SR14KillVolCD::SResource *data_) {
    CEventCS::SetData(data_);
    killdatatable = &data_->killeventdatatable;
}
void CR14KillVolCS::SetProperties(const CTableXT<SR14KillVolCD::SProperties> *) {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14KillVolCS::Initialize()
{
    int erval = CEventCS::Initialize();
    if (erval)
        return erval;
    unsigned __int64 dused = killdatatable->Used();
    targettables.Setup(CMemParmsT<unsigned __int64>(dused, 0), 0);
    targettables.GrowAll();
    for (unsigned __int64 i = 0; i < dused; ++i) {
        CTable<SActorGUID> &table = targettables[i];
        table.Setup(CMemParmsT<unsigned __int64>(64, 0));
    }
    killdisabled.Setup(mspace, killdatatable->Used());
    return 0;
}
}
}

namespace NRadEngine {
int NRadEngine::NRadGame::CR14KillVolCS::Shutdown()
{
    killdisabled.Reset();
    killdatatable = 0;
    return CEventCS::Shutdown();
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14KillVolCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    for (unsigned __int64 compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14KillVolCD::SProperties &cd = (*killdatatable)[components.entries[compidx].dataidx];
        if (cd.Instant())
            continue;
        float damage = cd.dps * dt;
        CTable<SActorGUID> &targets = Targets(components.entries[compidx].dataidx);
        for (unsigned __int64 targetidx = 0; targetidx < targets.Used(); ++targetidx) {
            SActorGUID target = targets[targetidx];
            CComponentHandle<CR14RadiationShieldsCS> hplayershields(GameSpaceMT(), target, kEmptySymbol);
            if (target.Valid()) {
                CR14RadiationShieldsCS::MT *shieldcs = hplayershields.ComponentSystem<CR14RadiationShieldsCS>();
                shieldcs->DeferredIrradiateSUs(hplayershields.Component(), damage, GameSpaceMT()->LevelName(),
                                               (ER14DamageType)cd.damagetype);
            }
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14KillVolCS::EnableKill(SCompactPoolHandle hpool, unsigned int enable) {
    if (enable && components.GetEntryIndex(hpool) >= components.numenabled)
        EnableComponent(hpool, eEnableComponent);
    unsigned short index = components.GetEntryIndex(hpool);
    if (enable)
        killdisabled.Clear(index);
    else
        killdisabled.Set(index);
}

}}

template<> unsigned int NRadEngine::CComponentHandle<NRadEngine::CPhysicsCS>::Valid() const;
namespace NRadEngine {
namespace NRadGame {
unsigned int CR14KillVolCS::KillEnabled(SCompactPoolHandle hpool) const
{
    return !killdisabled.True(components.GetEntryIndex(hpool));
}

void CR14KillVolCS::OnEnter(SCompactPoolHandle hpool, const SPhRegionEventRecord &record)
{
    CEventCS::OnEnter(hpool, record);
    if (!KillEnabled(hpool))
        return;
    SEventCI &ci = components.Get(hpool);
    SR14KillVolCD::SProperties &cd = (*killdatatable)[ci.dataidx];
    CPhBody *body = record.body.ResolveBody();
    CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(body);
    if (cd.Instant()) {
        CComponentHandle<CR14PlayerNavCS> hplayer;
        hplayer.Find(hphysics, kEmptySymbol);
        if (hplayer.Valid())
            hplayer.ComponentSystem<CR14PlayerNavCS>()->DeferredKillPlayer(hplayer.Component(), (ER14DamageType)cd.damagetype, (ER14DamageLimb)cd.limb, gamespace->LevelName());
    } else if (cd.DamageOnEnter()) {
        CComponentHandle<CR14PlayerNavCS> hplayer;
        hplayer.Find(hphysics, kEmptySymbol);
        if (hplayer.Valid()) {
            SActorGUID target = CPhysicsCS::ActorFromBody(body);
            CComponentHandle<CR14RadiationShieldsCS> hplayershields(gamespace, target, kEmptySymbol);
            CR14RadiationShieldsCS::MT *shieldcs = hplayershields.ComponentSystem<CR14RadiationShieldsCS>();
            shieldcs->DeferredIrradiateSUs(hplayershields.Component(), cd.dps, gamespace->LevelName(), (ER14DamageType)cd.damagetype);
        }
    } else if (hphysics.Valid()) {
        DeferredAddTarget(hpool, hphysics);
    }
}
}
}

template<> unsigned int NRadEngine::CComponentHandle<NRadEngine::CPhysicsCS>::Valid() const;

namespace NRadEngine { namespace NRadGame {

void CR14KillVolCS::OnExit(SCompactPoolHandle hpool, const SPhRegionEventRecord &record)
{
    CEventCS::OnExit(hpool, record);
    if (killdisabled.True(components.GetEntryIndex(hpool)))
        return;
    SR14KillVolCD::SProperties &cd = (*killdatatable)[components.Get(hpool).dataidx];
    auto body = record.body.ResolveBody();
    CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(body);
    if (!cd.damageapplied)
        return;
    if (!hphysics.Valid())
        return;
    DeferredRemoveTarget(hpool, hphysics);
}

}}

void NRadEngine::NRadGame::CR14KillVolCS::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CEventCS::Category_(); a1 = ::NRadEngine::CEventCS::Identity_(); } else ::NRadEngine::CEventCS::StaticParentInfo(a0, a1, a2 - 1); }
