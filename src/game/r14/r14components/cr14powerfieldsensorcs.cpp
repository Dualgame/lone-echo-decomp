#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
const CSymbol64 CR14PowerFieldSensorCS::kSensorEvents[] = {
    RAD_SYM("event_power_sensor_active"),
    RAD_SYM("event_power_sensor_inactive"),
};
}}

#include <stddef.h>
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitPowerSensorCI {
public:
    unsigned __int64 cystindex;
    unsigned __int64 creepindex;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitPowerSensorCI) == 16, "sizeof NRadEngine::NRadGame::SInitPowerSensorCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPowerSensorCI, cystindex) == 0, "offsetof NRadEngine::NRadGame::SInitPowerSensorCI::cystindex");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPowerSensorCI, creepindex) == 8, "offsetof NRadEngine::NRadGame::SInitPowerSensorCI::creepindex");
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/numerics/ccylinder.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/r14/r14components/sr14powerruntimedata.h"
#include <float.h>

#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine {

void RadixSortData(unsigned int *__restrict inputdata, unsigned int *__restrict sorteddata, unsigned __int64 count);

namespace NRadGame {

void RemoveDuplicates(CTable<unsigned int> &t, CTable<unsigned int> &s)
{
    if (t.Used() <= 1)
        return;

    s.SetUsed(t.Used(), 0);
    RadixSortData(t.Get(), s.Get(), t.Used());
    t.RemoveAll();
    t.Grow(s[0]);

    for (unsigned __int64 i = 1; i < s.Used(); ++i) {
        const unsigned int &val = s[i];
        if (val != t.GetLast())
            t.Grow(val);
    }
}

}
}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::SSensorRuntimeData::Initialize(unsigned __int64 count) {
    CMemParmsT<unsigned __int64> parms(count, 0);
    levelspacepositions.Setup(parms);
    levelspacepositions.GrowAll();
    dynamics.Setup(parms);
    dynamics.GrowAll();
    statics.Setup(parms);
    statics.GrowAll();
    oldpower.Setup(parms);
    oldpower.GrowAll(0.0f);
    closestdistsqd.Setup(parms);
    closestdistsqd.GrowAll();
    closestlevelpositions.Setup(parms);
    closestlevelpositions.GrowAll();
    closestdynamics.Setup(parms);
    closestdynamics.GrowAll();
    triggernear.Setup(parms);
    if (count > 0)
        triggernear.Grow(count);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::SSensorRuntimeData::ClearStatics()
{
    statics.SetAllEntries(0.0f);
}

void CR14PowerFieldSensorCS::SSensorRuntimeData::ClearDynamics()
{
    dynamics.SetAllEntries(0.0f);
    closestdistsqd.SetAllEntries(FLT_MAX);
    closestlevelpositions.SetAllEntries(C3Vector::zero);
    if (triggernear.Used() > 0)
        triggernear.ClearAll();
    for (unsigned __int64 i = 0; i < closestdynamics.Used(); ++i)
        closestdynamics[i].Invalidate();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::SSensorRuntimeData::SaveLoad(CGameSaveStream &s, CncaGame &game)
{
    s.CopyTable(levelspacepositions);
    s.CopyTable(dynamics);
    s.CopyTable(statics);
    s.CopyTable(oldpower);
    s.CopyTable(closestdistsqd);
    s.CopyTable(closestlevelpositions);
    s.Copy(triggernear);
    if (s.Loading()) {
        levelspacepositions.GrowAll();
        dynamics.GrowAll();
        statics.GrowAll();
        oldpower.GrowAll(0.0f);
        closestdistsqd.GrowAll();
        closestlevelpositions.GrowAll();
        closestdynamics.GrowAll();
    }
    unsigned __int64 numclosestdynamics = closestdynamics.Used();
    unsigned __int64 maxclosestdynamics = closestdynamics.Allocated();
    s.Copy(numclosestdynamics);
    if (s.Loading())
        closestdynamics.SetUsed(CMath::Min(numclosestdynamics, maxclosestdynamics));
    if (s.Saving()) {
        for (unsigned __int64 i = 0; i < numclosestdynamics; ++i)
            closestdynamics[i].SaveLoad(s, game);
    } else {
        for (unsigned __int64 i = 0; i < numclosestdynamics && i < closestdynamics.Used(); ++i)
            closestdynamics[i].SaveLoad(s, game);
        for (unsigned __int64 i = closestdynamics.Used(); i < numclosestdynamics; ++i) {
            CComponentHandle<CR14PowerCS> temp;
            temp.SaveLoad(s, game);
        }
        closestdynamics.GrowAll();
    }
}
}}
namespace NRadEngine {
namespace NRadGame {
int SR14PowerFieldSensorCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle) {
    hself.SaveLoad(s, *cs.GameSpaceMT()->GetST()->Game());
    s.Copy(actor);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14PowerFieldSensorCS::SaveLoadInternal(CGameSaveStream& s)
{
    int erval = SaveLoadComponentInstances(s, components);
    if (erval != 0)
        return erval;
    CncaGame& game = *gamespace->GetST()->game;
    for (unsigned __int64 i = 0; i < 2; ++i)
        rtdata[i].SaveLoad(s, game);
    s.CopyTable(poweredcreeprefcounts);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerFieldSensorCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerFieldSensorCS::InitSensorCI(SR14PowerFieldSensorCI &ci, const SR14PowerFieldSensorCD::SResource &data, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitPowerSensorCI &init = *(SInitPowerSensorCI *)context;
    const SR14PowerFieldSensorCD::SProperties &cd = data.datatable[dataidx];
    ci.dataidx = dataidx;
    ci.hself.Set(GetMT(), comphandle);
    ci.actor = SActor(data.lookuptable[dataidx].actorid);
    ci.rtdataidx = cd.IsCreep() ? init.creepindex++ : init.cystindex++;
    ci.refcountidx = poweredcreeprefcounts.FindKey(cd.lookup.actornodeid);
    CLocalComponentHandle<CTransformCS> htransform;
    htransform.Find(gamespace, ci.actor, kEmptySymbol);
    SSensorRuntimeData &rt = cd.IsCreep() ? rtdata[1] : rtdata[0];
    rt.levelspacepositions[ci.rtdataidx] = htransform.ComponentSystem<CTransformCS>()->LocalTransform(htransform.Component()).T();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::UpdatePlayerChecks()
{
    for (unsigned __int64 i = 0; i < 3; ++i)
        nearplayer[i].RemoveAll();
    CComponentHandle<CR14PlayerNavCS> hplayer;
    hplayer.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayer.Valid())
        return;
    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayerpool = hplayer.Component();
    C3Vector playerlhandworldpos = playercs->FinalLeftHandTransform(hplayerpool, 1).T();
    C3Vector playerrhandworldpos = playercs->FinalRightHandTransform(hplayerpool, 1).T();
    C3Vector playerworldpos = playercs->FinalTransform(hplayerpool).T();
    CSphere sphere[3];
    sphere[0] = CSphere(playerlhandworldpos, 0.5f);
    sphere[1] = CSphere(playerrhandworldpos, 0.5f);
    sphere[2] = CSphere(playerworldpos, 0.5f);
    CTransfQ tolevel;
    CTransfQ toworld;
    gamespace->ComputeWorldToLevel(tolevel);
    gamespace->ComputeLevelToWorld(toworld);
    CMemParmsT<unsigned __int64> mp(data->datatable.Used(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<unsigned int> intersections(mp);
    for (unsigned __int64 i = 0; i < 3; ++i) {
        intersections.SetUsed(0);
        sphere[i].c *= tolevel;
        data->creeptree.Query(sphere[i], intersections);
        for (unsigned __int64 resultidx = 0; resultidx < intersections.Used() && nearplayer[i].Used() < 10; ++resultidx) {
            const unsigned int &sensoridx = intersections[resultidx];
            if (rtdata[1].oldpower[sensoridx] > 0.0f) {
                const CSphere &sensor = data->datatable[sensoridx].sphere;
                C3Vector diff = sphere[i].c - sensor.c;
                float dist = diff.Mag();
                C3Vector pos = diff / dist * sensor.r + sensor.c;
                nearplayer[i].Grow(CPair<float, C3Vector>(dist - sensor.r, pos * toworld));
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerFieldSensorCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    const CSet<CSymbol64, CTable> &actorset = data->creepactorset;
    unsigned __int64 actorcount = actorset.Used();
    poweredcreeprefcounts.Setup(CMemParmsT<unsigned __int64>(actorcount, 0, CMemoryContext::CurrentPtr()));
    for (unsigned __int64 i = 0; i < actorcount; ++i)
        poweredcreeprefcounts.InsertSorted(actorset[i], 0ULL);
    SInitPowerSensorCI init = {0, 0};
    rtdata[0].Initialize(data->cystcount);
    rtdata[0].ClearDynamics();
    rtdata[0].ClearStatics();
    rtdata[1].Initialize(data->creepcount);
    rtdata[1].ClearDynamics();
    rtdata[1].ClearStatics();
    for (unsigned __int64 i = 0; i < 3; ++i)
        nearplayer[i].Setup(CMemParmsT<unsigned __int64>(10, 0, CMemoryContext::CurrentPtr()));
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(data, components, &CR14PowerFieldSensorCS::InitSensorCI, &init));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerFieldSensorCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::Update()
{
    for (unsigned short iused = 0, numenabled = components.numenabled; iused < numenabled; ++iused) {
        const SR14PowerFieldSensorCI &ci = components.entries[iused];
        const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
        int iscreep = cd.IsCreep() ? 1 : 0;
        float &power = rtdata[iscreep].oldpower[ci.rtdataidx];
        float newpower = rtdata[iscreep].dynamics[ci.rtdataidx] + rtdata[iscreep].statics[ci.rtdataidx];
        if (power <= 0.0f && newpower > 0.0f) {
            FireEvent(components.HandleFromCompactIndex(iused), eActiveEvent);
            if (iscreep == 1) {
                unsigned __int64 &refcount = poweredcreeprefcounts.GetValue(ci.refcountidx);
                ++refcount;
            }
        } else if (power > 0.0f && newpower <= 0.0f) {
            FireEvent(components.HandleFromCompactIndex(iused), eInactiveEvent);
            if (iscreep == 1) {
                unsigned __int64 &refcount = poweredcreeprefcounts.GetValue(ci.refcountidx);
                --refcount;
            }
        }
        power = newpower;
    }
    UpdatePlayerChecks();
    for (unsigned __int64 i = 0; i < 2; ++i) {
        rtdata[i].ClearDynamics();
        rtdata[i].ClearStatics();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::FireEvent(SCompactPoolHandle hcomponent, ESensorEvent eventtype) const
{
    RAD_ASSERT(eventtype <= eInactiveEvent);
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[components.Get(hcomponent).dataidx];
    gamespace->SendComponentEvent(kSensorEvents[eventtype], ComponentOwner(hcomponent), cd.lookup.name);
    if (eventtype == eActiveEvent && cd.activeevent != kEmptySymbol)
        gamespace->SendComponentEvent(cd.activeevent, ComponentOwner(hcomponent), cd.lookup.name);
    else if (eventtype == eInactiveEvent && cd.inactiveevent != kEmptySymbol)
        gamespace->SendComponentEvent(cd.inactiveevent, ComponentOwner(hcomponent), cd.lookup.name);
}
}}

namespace NRadEngine { namespace NRadGame {
const CSphere &CR14PowerFieldSensorCS::GetSphereData(const SCompactPoolHandle &hnd) const { return data->datatable[components.Get(hnd).dataidx].sphere; }
}}

namespace NRadEngine { namespace NRadGame {
const CTable<CPair<float, C3Vector> > *CR14PowerFieldSensorCS::GlobalCreepPlayerInteractions(unsigned int appendage)
{
    CMemParmsT<unsigned __int64> mparms(CGlobal<CR14Game, 0>::Instance()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14PowerFieldSensorCS::MT *> scs(mparms);
    CGlobal<CR14Game, 0>::Instance()->GlobalGameSpaceMT()->GlobalFindComponentSystemMT<CR14PowerFieldSensorCS>(&scs);
    for (unsigned __int64 i = 0; i < scs.Used(); ++i) {
        const CTable<CPair<float, C3Vector> > &interactiondata = scs[i]->CreepPlayerInteractions(appendage);
        if (interactiondata.Used() > 0)
            return &interactiondata;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::RecalculateStaticPower(const SR14PowerUpdate &update)
{
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    CMemParmsT<unsigned __int64> mp(data->datatable.Used() * 16, 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<unsigned int> intersections(mp);
    CTable<unsigned int> results(mp);
    CTable<unsigned int> sortedresults(mp);
    for (unsigned __int64 stindex = 0; stindex < update.staticupdatequeue->Used(); ++stindex) {
        const unsigned int poweridx = (*update.staticupdatequeue)[stindex];
        const float power = (*update.powers)[poweridx];
        const float activepower = (*update.activepowers)[poweridx];
        const CTable<CSphere> &spheres = (*update.worldspheres)[poweridx];
        const CTable<COBB> &boxes = (*update.worldboxes)[poweridx];
        const CTable<CCylinder> &cylinders = (*update.worldcylinders)[poweridx];
        if (power == 0.0f || power < activepower)
            continue;
        results.SetUsed(0);
        sortedresults.SetUsed(0);
        for (unsigned __int64 shapeidx = 0; shapeidx < spheres.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            CSphere sphere = spheres[shapeidx];
            sphere.c = sphere.c * worldtolevel;
            data->cysttree.Query(sphere, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        for (unsigned __int64 shapeidx = 0; shapeidx < boxes.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            COBB obb = boxes[shapeidx].Transform(worldtolevel);
            data->cysttree.Query(obb, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        for (unsigned __int64 shapeidx = 0; shapeidx < cylinders.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            CCylinder cylinder = cylinders[shapeidx].Transform(worldtolevel);
            data->cysttree.Query(cylinder, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        RemoveDuplicates(results, sortedresults);
        for (unsigned __int64 resultidx = 0; resultidx < results.Used(); ++resultidx)
            CSysThread::AtomicAddReal(&rtdata[0].statics[results[resultidx]], power);
        results.SetUsed(0);
        sortedresults.SetUsed(0);
        for (unsigned __int64 shapeidx = 0; shapeidx < spheres.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            CSphere sphere = spheres[shapeidx];
            sphere.c = sphere.c * worldtolevel;
            data->creeptree.Query(sphere, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        for (unsigned __int64 shapeidx = 0; shapeidx < boxes.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            COBB obb = boxes[shapeidx].Transform(worldtolevel);
            data->creeptree.Query(obb, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        for (unsigned __int64 shapeidx = 0; shapeidx < cylinders.Used(); ++shapeidx) {
            intersections.SetUsed(0);
            CCylinder cylinder = cylinders[shapeidx].Transform(worldtolevel);
            data->creeptree.Query(cylinder, intersections);
            if (results.Used() + intersections.Used() > results.Allocated())
                RemoveDuplicates(results, sortedresults);
            results.Append(intersections);
        }
        RemoveDuplicates(results, sortedresults);
        for (unsigned __int64 resultidx = 0; resultidx < results.Used(); ++resultidx)
            CSysThread::AtomicAddReal(&rtdata[1].statics[results[resultidx]], power);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerFieldSensorCS::AddDynamicPower(const SR14PowerUpdate &update)
{
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    CMemParmsT<unsigned __int64> mp(data->datatable.Used(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<unsigned int> intersections(mp);
    for (unsigned __int64 i = 0; i < update.dynamicupdatequeue->Used(); ++i) {
        const unsigned int poweridx = (*update.dynamicupdatequeue)[i];
        const float &power = (*update.powers)[poweridx];
        CSphere sphere = (*update.worldspheres)[poweridx][0];
        sphere.c = sphere.c * worldtolevel;
        CComponentHandle<CR14PowerCS> &hpower = (*update.handles)[poweridx];
        intersections.SetUsed(0);
        data->cysttree.Query(sphere, intersections);
        SSensorRuntimeData &cystdata = rtdata[0];
        for (unsigned __int64 resultidx = 0; resultidx < intersections.Used(); ++resultidx) {
            const unsigned int &sensoridx = intersections[resultidx];
            CSysThread::AtomicAddReal(&cystdata.dynamics[sensoridx], power);
            float distsqd = (cystdata.levelspacepositions[sensoridx] - sphere.c).SquaredMag();
            if (distsqd < cystdata.closestdistsqd[sensoridx]) {
                cystdata.closestdistsqd[sensoridx] = distsqd;
                cystdata.closestlevelpositions[sensoridx] = sphere.c;
                cystdata.closestdynamics[sensoridx] = hpower;
                if (update.cantrigger->True(poweridx))
                    cystdata.triggernear.Set(sensoridx);
            }
        }
        intersections.SetUsed(0);
        data->creeptree.Query(sphere, intersections);
        SSensorRuntimeData &creepdata = rtdata[1];
        for (unsigned __int64 resultidx = 0; resultidx < intersections.Used(); ++resultidx) {
            const unsigned int &sensoridx = intersections[resultidx];
            CSysThread::AtomicAddReal(&creepdata.dynamics[sensoridx], power);
            float distsqd = (creepdata.levelspacepositions[resultidx] - sphere.c).SquaredMag();
            if (distsqd < creepdata.closestdistsqd[sensoridx]) {
                creepdata.closestdistsqd[sensoridx] = distsqd;
                creepdata.closestlevelpositions[sensoridx] = sphere.c;
                creepdata.closestdynamics[sensoridx] = hpower;
                if (update.cantrigger->True(poweridx))
                    creepdata.triggernear.Set(sensoridx);
            }
        }
    }
}
}}
