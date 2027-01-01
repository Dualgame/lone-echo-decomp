#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "engine/libs/components/cmodelcs.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "numerics/c3vector.h"
#include "components/ctransformcs.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cncagamespace.h"
#include <limits>
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kPooledMarkerName = CSymbol64(RAD_SYM("r14_objective_marker"));
static const CSymbol64 kMarkerOccluded = RAD_SYM("MarkerOccluded");
static const CSymbol64 kMarkerUnoccluded = RAD_SYM("MarkerUnoccluded");
}}
#include "engine/libs/essentials/utils.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
extern const unsigned __int64 kR14EnableObjectiveMarkers;
namespace NRadGame {
unsigned int ObjectiveLoaded(const CR14ObjectiveTrackerCS::SObjectiveRuntimeData &, float);
}
}

namespace NRadEngine {
NRadGame::CR14ObjectiveTrackerUI::CR14ObjectiveTrackerUI() : globalgamespace(nullptr), eventcbhandle((unsigned __int64)-1), scriptcs(nullptr), compuidatafrontbufidx(0), nextarmuiid(0), currentlyviewedidx((unsigned __int64)-1), markertoggled(kEmptySymbol)
{
}
}

namespace NRadEngine {
int NRadGame::CR14ObjectiveTrackerUI::Initialize(CR14ObjectiveTrackerCS *tracker_, CncaGameSpace::MT *globalgamespace_)
{
    globalgamespace = globalgamespace_;
    tracker = tracker_;
    if (kR14EnableObjectiveMarkers) {
        scriptcs = globalgamespace->FindComponentSystemMT<CScriptCS>();
        transformcs = globalgamespace->FindComponentSystemMT<CTransformCS>();
        CR14Game *game = globalgamespace->GameMT<CR14Game>();
        playernav.Find(game->GlobalGameSpace()->GetMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
        if (!playernav.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14objectivetrackercs.cpp", 73, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
        AllocateMarkerActorsFromPool();
        objectivenametomarkerindex.Setup(CMemParmsT<unsigned __int64>(16, 0, CMemoryContext::CurrentPtr()));
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ObjectiveTrackerUI::Shutdown()
{
    if (globalgamespace && eventcbhandle != (unsigned __int64)-1) {
        globalgamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventcbhandle);
        eventcbhandle = (unsigned __int64)-1;
    }
    return 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerUI::DrawObjectiveMarker(const SMarkerUIData &data)
{
    if (!markerstodraw.Full())
        markerstodraw.Grow(data);
    else
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Trying to draw more than %llu objective markers. Please reduce active objectives or contact a programmer.", markerstodraw.Max()); } while (0);
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerUI::DrawCompObjectives(CFixedTable<SCompUIData,64> &datas)
{
    unsigned __int64 backbufidx = (compuidatafrontbufidx - 1) % 2;
    for (unsigned __int64 i = 0; i < datas.Used(); ++i)
        compuidatabufs[backbufidx].Grow(datas[i]);
}
}

namespace NRadEngine {
CSymbol64 NRadGame::CR14ObjectiveTrackerUI::CurrentlyViewedName() const
{
    if (currentlyviewedidx == (unsigned __int64)-1)
        return kEmptySymbol;
    else
        return compuidatabufs[compuidatafrontbufidx][sortedprimaryidxs[currentlyviewedidx]].name;
}
}

namespace NRadEngine {
namespace NRadGame {
CR14ObjectiveTrackerUI::SUIUpdateResults CR14ObjectiveTrackerUI::Update()
{
    SUIUpdateResults results;
    markertoggled = kEmptySymbol;
    results.needsexclusiveupdate = 0;
    if (kR14EnableObjectiveMarkers) {
        for (unsigned __int64 i = 0; i < markeractors.Used(); ++i)
            markeractors[i].flags.Clear(4, 0);
        const C3Vector playerpos = playernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(playernav.Component()).T();
        for (unsigned __int64 i = 0; i < markerstodraw.Used(); ++i) {
            const SMarkerUIData &uidata = markerstodraw[i];
            const CSymbol64 objname = uidata.objname;
            const float disttoplayersq = (playerpos - uidata.disttestpos).SquaredMag();
            if (std::numeric_limits<float>::infinity() != uidata.mindist && disttoplayersq < uidata.mindist * uidata.mindist)
                continue;
            if (std::numeric_limits<float>::infinity() != uidata.maxdist && disttoplayersq > uidata.maxdist * uidata.maxdist)
                continue;
            unsigned __int64 markeractoridx = (unsigned __int64)-1;
            unsigned __int64 valueidx = (unsigned __int64)-1;
            if (objectivenametomarkerindex.FindKey(objname, valueidx)) {
                markeractoridx = objectivenametomarkerindex.GetValue(valueidx);
            } else {
                for (markeractoridx = 0; markeractoridx < markeractors.Used(); ++markeractoridx) {
                    if (markeractors[markeractoridx].flags.False(2)) {
                        SMarkerActor &actor = markeractors[markeractoridx];
                        objectivenametomarkerindex.AddKeySorted(objname, markeractoridx);
                        actor.flags.Set(2, 0);
                        actor.objname = objname;
                        RAD_ASSERT(actor.flags.False(8));
                        break;
                    }
                }
                if (markeractoridx >= markeractors.Used())
                    markeractoridx = (unsigned __int64)-1;
            }
            markeractors[markeractoridx].flags.Set(4, 0);
            markeractors[markeractoridx].targetworldpos = uidata.worldpos;
        }
        for (unsigned __int64 i = 0; i < markeractors.Used(); ++i) {
            SMarkerActor &actor = markeractors[i];
            if (actor.flags.True(2)) {
                if (actor.flags.True(4)) {
                    if (actor.flags.False(8) && actor.scriptfunctionsentinel == 0) {
                        RAD_ASSERT(actor.markerscriptcomp.Valid());
                        if (scriptcs->FunctionExists(actor.markerscriptcomp, RAD_SYM("Activate")))
                            scriptcs->DeferredFunctionCall(actor.markerscriptcomp, RAD_SYM("Activate"), &actor.scriptfunctionsentinel, actor.scriptfunctionmem, kEmptySymbol, kEmptySymbol, 0);
                        actor.flags.Set(8, 0);
                    }
                    const C3Vector targetlocalpos = actor.targetworldpos * transformcs->ComputeWorldToParentTransfQ(actor.attachtransformcomp);
                    transformcs->DeferredSetLocalPosition(actor.attachtransformcomp, targetlocalpos);
                } else if (actor.scriptfunctionsentinel == 0) {
                    RAD_ASSERT(actor.flags.True(8));
                    if (scriptcs->FunctionExists(actor.markerscriptcomp, RAD_SYM("Deactivate")))
                        scriptcs->DeferredFunctionCall(actor.markerscriptcomp, RAD_SYM("Deactivate"), &actor.scriptfunctionsentinel, actor.scriptfunctionmem, kEmptySymbol, kEmptySymbol, 0);
                    actor.flags.Clear(2, 0);
                    actor.flags.Clear(8, 0);
                    objectivenametomarkerindex.RemoveKey(actor.objname);
                    objectivenametomarkerindex.Prepare();
                }
            }
        }
    }
    unsigned __int64 &frontbufidx = compuidatafrontbufidx;
    unsigned __int64 backbufidx = (frontbufidx + 1) % 2;
    markerstodraw.RemoveAll();
    results.uidirty = 0;
    if (compuidatabufs[backbufidx].Used() != compuidatabufs[frontbufidx].Used()) {
        results.uidirty = 1;
    } else {
        for (unsigned __int64 i = 0, used = compuidatabufs[backbufidx].Used(); i < used; ++i) {
            const SCompUIData &backdata = compuidatabufs[backbufidx][i];
            const SCompUIData &frontdata = compuidatabufs[frontbufidx][i];
            if ((__int64)backdata.name != (__int64)frontdata.name || backdata.viewed != frontdata.viewed) {
                results.uidirty = 1;
                break;
            }
        }
    }
    CSymbol64 viewedobjective = kEmptySymbol;
    if (results.uidirty) {
        const CFixedTable<SCompUIData, 64> &compuidata = compuidatabufs[frontbufidx];
        RAD_ASSERT(armuiids.Used() == sortedprimaryidxs.Used());
        for (unsigned __int64 i = 0; i < sortedprimaryidxs.Used(); ++i) {
            if (currentlyviewedidx == i) {
                const unsigned int primidx = sortedprimaryidxs[i];
                viewedobjective = compuidata[primidx].name;
            }
        }
        armuiids.RemoveAll();
    }
    compuidatabufs[frontbufidx].RemoveAll();
    swap(frontbufidx, backbufidx);
    if (results.uidirty) {
        const CFixedTable<SCompUIData, 64> &compuidata = compuidatabufs[frontbufidx];
        currentlyviewedidx = (unsigned __int64)-1;
        sortedprimaryidxs.RemoveAll();
        sortedallidxs.RemoveAll();
        for (unsigned int primidx = 0; primidx < compuidata.Used(); ++primidx) {
            if ((__int64)compuidata[primidx].uiparentname != (__int64)kEmptySymbol)
                continue;
            const CSymbol64 prim = compuidata[primidx].name;
            sortedprimaryidxs.Grow(primidx);
            sortedallidxs.Grow(primidx);
            for (unsigned int nprimidx = 0; nprimidx < compuidata.Used(); ++nprimidx) {
                if (compuidata[nprimidx].uiparentname == kEmptySymbol)
                    continue;
                if (compuidata[nprimidx].uiparentname == prim)
                    sortedallidxs.Grow(nprimidx);
            }
        }
        for (unsigned int i = 0; i < sortedprimaryidxs.Used(); ++i) {
            const SCompUIData &data = compuidata[sortedprimaryidxs[i]];
            if (data.name == viewedobjective)
                currentlyviewedidx = i;
            const unsigned __int64 newarmuiid = nextarmuiid++;
            armuiids.Grow(newarmuiid);
        }
    }
    return results;
}
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerUI::AllocateMarkerActorsFromPool()
{
    for (unsigned __int64 i = 0; i < 16; ++i) {
        markeractors.Grow();
        SMarkerActor &marker = markeractors[i];
        if (marker.flags.False(1)) {
            marker.actor = scriptcs->GameSpaceMT()->GetST()->AllocatePooledActor(kPooledMarkerName);
            if (!marker.actor.Valid()) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Ran out of pooled objective markers, contact a programmer."); } while (0);
                return;
            }
            marker.markerscriptcomp = scriptcs->Component(marker.actor.actor, kEmptySymbol);
            if (!scriptcs->IsComponentValid(marker.markerscriptcomp))
                return;
            if (i == 0) {
                if (!scriptcs->FunctionExists(marker.markerscriptcomp, RAD_SYM("Activate")))
                    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective marker is missing 'Activate' function on ncaScript!"); } while (0);
                if (!scriptcs->FunctionExists(marker.markerscriptcomp, RAD_SYM("Deactivate")))
                    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective marker is missing 'Deactivate' function on ncaScript!"); } while (0);
            }
            marker.attachtransformcomp = transformcs->Component(marker.actor.actor, RAD_SYM("attachTransform"));
            if (!transformcs->IsComponentValid(marker.attachtransformcomp))
                return;
            marker.flags.Set(1, 0);
        }
        marker.flags.Clear(2, 0);
        marker.flags.Clear(4, 0);
    }
}
}

namespace NRadEngine {
NRadGame::CR14ObjectiveTrackerCS::CR14ObjectiveTrackerCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr), firstfreeobjective(0)
{
}
}

namespace NRadEngine {
int NRadGame::CR14ObjectiveTrackerCS::Initialize()
{
    objectives.Setup(CMemParmsT<unsigned __int64>(1024, 0, CMemoryContext::CurrentPtr()), 0);
    visiblemarkers.Setup(CMemParmsT<unsigned __int64>(16, 0, CMemoryContext::CurrentPtr()));
    updateset.Setup(CMemParmsT<unsigned __int64>(updatequeue.MaxSize(), 0, CMemoryContext::CurrentPtr()));
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ObjectiveTrackerCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    CncaGameSpace::MT* gs = gamespace->GameMT<CR14Game>()->GlobalGameSpaceMT();
    RAD_RETURN_ON_ERROR(objui.Initialize(this, gs));
    objectives.Prepare();
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {

int CR14ObjectiveTrackerCS::Shutdown()
{
    objectives.Reset();
    RAD_RETURN_ON_ERROR(objui.Shutdown());
    return 0;
}
}
}

namespace NRadEngine {
NRadEngine::SComponentGUID NRadEngine::NRadGame::CR14ObjectiveTrackerCS::ComponentGUID(NRadEngine::SCompactPoolHandle hcomp) const
{
    return NRadEngine::SComponentGUID(GameSpaceMT()->LevelName(), ComponentID(hcomp));
}
}

namespace NRadEngine { namespace NRadGame {
SComponentID CR14ObjectiveTrackerCS::ComponentID(SCompactPoolHandle hcomp) const {
    SComponentID id;
    SActor player;
    CncaGameSpace::MT *gs = gamespace;
    if (gamespace->ActorMT(NRadGame::CR14Utils::kActorIDPlayer, gs, player))
        id = SComponentID(player, kEmptySymbol);
    return id;
}
}}

namespace NRadEngine { namespace NRadGame {
SActor CR14ObjectiveTrackerCS::ComponentOwner(SCompactPoolHandle hcomp) const {
    SActor player;
    CncaGameSpace::MT *gs = gamespace;
    gamespace->ActorMT(NRadGame::CR14Utils::kActorIDPlayer, gs, player);
    return player;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::IsComponentValid(SCompactPoolHandle) const { return 1; }
}}

namespace NRadEngine {
int NRadGame::CR14ObjectiveTrackerCS::SaveLoadInternal(CGameSaveStream &s)
{
    float curtimeseconds = GameSpaceClock()->TotalTimeSeconds();
    unsigned __int64 nobjectives = objectives.Used();
    s.Copy(nobjectives);
    if (s.Loading()) {
        objectives.RemoveAll();
        updatequeue.Reset();
        updateset.RemoveAll();
    }
    CncaGame &game = *gamespace->GetST()->Game();
    for (unsigned __int64 i = 0; i < nobjectives; ++i) {
        if (s.Loading())
            objectives.Grow();
        CSimpleKey<SObjectiveRuntimeData, CSymbol64> &keyval = objectives[i];
        s.Copy(keyval.identifier);
        SObjectiveRuntimeData &obj = keyval.value;
        s.Copy(obj.fixed);
        s.Copy(obj.title);
        s.Copy(obj.description);
        s.Copy(obj.interruptiblecinshead);
        s.Copy(obj.completedependencieshead);
        s.Copy(obj.activerequirescompletehead);
        s.Copy(obj.activerequiresactivehead);
        s.Copy(obj.dependantshead);
        s.Copy(obj.secondarieshead);
        s.Copy(obj.playdependencieshead);
        s.Copy(obj.interruptobjectiveshead);
        s.Copy(obj.flags);
        s.Copy(obj.nagcount);
        s.Copy(obj.numcinobjectivependingentries);
        s.Copy(obj.numcinobjectiveactiveentries);
        s.Copy(obj.numcinobjectiveplayfinished);
        s.Copy(obj.numcinobjectivefinalizefinished);
        SaveLoadWorldPosition(s, obj.fixedmarkerworldpos);
        obj.markertargetxf.SaveLoad(s, game);
        float becameactivetimedelta = obj.becameactivetime == std::numeric_limits<float>::infinity() ? std::numeric_limits<float>::infinity() : obj.becameactivetime - curtimeseconds;
        float lastlivetimedelta = obj.lastlivetime - curtimeseconds;
        float lastnagtimedelta = obj.lastnagtime - curtimeseconds;
        s.Copy(becameactivetimedelta);
        s.Copy(lastlivetimedelta);
        s.Copy(lastnagtimedelta);
        if (s.Loading()) {
            if (becameactivetimedelta == std::numeric_limits<float>::infinity())
                obj.becameactivetime = std::numeric_limits<float>::infinity();
            else
                obj.becameactivetime = curtimeseconds + becameactivetimedelta;
            obj.lastlivetime = curtimeseconds + lastlivetimedelta;
            obj.lastnagtime = curtimeseconds + lastnagtimedelta;
        }
    }
    s.CopyTable(objectivelists);
    s.Copy(firstfreeobjective);
    s.CopyTable(visiblemarkers);
    s.CopyTable(activeobjectives);
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14ObjectiveTrackerCS::GetOrCreateObjective(CSymbol64 name, unsigned __int64 legacyid, SObjectiveRuntimeData *&result)
{
    if (name == kEmptySymbol)
        return 0;
    unsigned __int64 idx = objectives.FindKey(name);
    if (idx == (unsigned __int64)-1) {
        if (objectives.Used() < objectives.Allocated()) {
            objectives.AddKeySorted(name);
            idx = objectives.FindKey(name);
            result = &objectives.GetValue(idx);
            result->flags.Set(0x800, 0);
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to register objective %s, but buffer is full!", name.String()); } while (0);
            return 0;
        }
    } else {
        result = &objectives.GetValue(idx);
    }
    return 1;
}
}

namespace NRadEngine {

namespace NRadGame {

unsigned int CR14ObjectiveTrackerCS::Objective(CSymbol64 name, unsigned __int64 legacyid, const SObjectiveRuntimeData *& result) const
{
    if (name == kEmptySymbol)
        name = CSymbol64(legacyid);
    unsigned __int64 idx;
    if (!objectives.FindKey(name, idx))
        return 0;
    result = &objectives.GetValue(idx);
    return 1;
}

}

}
namespace NRadEngine {

unsigned int NRadGame::CR14ObjectiveTrackerCS::Objective(CSymbol64 name, unsigned __int64 legacyid, SObjectiveRuntimeData *&result)
{
    objectives.Prepare();
    if (name == kEmptySymbol)
        name = LegacyIDToSymbol(legacyid);
    unsigned __int64 idx;
    if (!objectives.FindKey(name, idx))
        return 0;
    result = &objectives.GetValue(idx);
    return 1;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14ObjectiveTrackerCS::ObjectiveComplete(CSymbol64 name, unsigned __int64 legacyid) const
{
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, legacyid, obj))
        return obj->flags.True(1);
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14ObjectiveTrackerCS::ObjectiveActive(CSymbol64 name, unsigned __int64 legacyid) const
{
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, legacyid, obj))
        return obj->flags.True(0x10);
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::ObjectiveRetired(CSymbol64 name) const {
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, (unsigned __int64)-1, obj))
        return obj->flags.True(0x1000);
    return 0;
}
}}

namespace NRadEngine {
CSymbol64 NRadGame::CR14ObjectiveTrackerCS::LegacyIDToSymbol(unsigned __int64 legacyid)
{
    return CSymbol64(legacyid);
}
}

namespace NRadEngine { namespace NRadGame {
float CR14ObjectiveTrackerCS::TimeActive(CSymbol64 name) const
{
    const SObjectiveRuntimeData* obj = 0;
    float currenttime = GameSpaceClock()->TotalTimeSeconds();
    if (Objective(name, (unsigned __int64)-1, obj) && obj->becameactivetime != std::numeric_limits<float>::infinity())
        return currenttime - obj->becameactivetime;
    return std::numeric_limits<float>::infinity();
}
}}

namespace NRadEngine {
unsigned __int64 NRadGame::CR14ObjectiveTrackerCS::NumActiveArmComputerSecondariesForPrimary(const SObjectiveRuntimeData &obj) const
{
    unsigned __int64 count = 0;
    unsigned __int64 nextlistentry = obj.secondarieshead;
    while (nextlistentry != (unsigned __int64)-1) {
        const SObjectiveListEntry &entry = objectivelists[nextlistentry];
        const SObjectiveRuntimeData *secondary;
        if (Objective(entry.name, (unsigned __int64)-1, secondary)) {
            unsigned int show = 1;
            if (secondary->flags.False(0x10) || secondary->fixed.flags.False(4))
                show = 0;
            if (secondary->fixed.flags.True(0x800) && secondary->flags.False(0x400))
                show = 0;
            if (show)
                ++count;
        }
        nextlistentry = entry.next;
    }
    return count;
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14ObjectiveTrackerCS::MarkerPosition(const SObjectiveRuntimeData& obj) const
{
    C3Vector pos = obj.fixedmarkerworldpos;
    if (obj.markertargetxf.Valid())
        pos = obj.markertargetxf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(obj.markertargetxf.Component()).T();
    return pos;
}
}}

namespace NRadEngine {
unsigned int NRadGame::CR14ObjectiveTrackerCS::MarkerVisible(CSymbol64 name, unsigned __int64 legacyid) const
{
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, legacyid, obj))
        return obj->flags.True(0x100);
    return 0;
}
}

namespace NRadEngine {
CSymbol64 NRadGame::CR14ObjectiveTrackerCS::ActiveArmComputerPrimaryObjectiveByIndex(unsigned __int64 primaryidx) const
{
    CFixedTable16<SObjectiveRuntimeData *> sortedobjs;
    static const unsigned __int64 lastidx = sortedobjs.Max() - 1;
    auto sortfun = [](const SObjectiveRuntimeData *l, const SObjectiveRuntimeData *r) -> __int64 {
        __int64 comparepri = CompareSimpleTypes<unsigned int, unsigned int>::Compare(l->fixed.uipriority, r->fixed.uipriority);
        if (comparepri != 0)
            return -comparepri;
        return CompareSimpleTypes<float, float>::Compare(l->becameactivetime, r->becameactivetime);
    };
    for (unsigned __int64 iused = 0, used = objectives.Used(); iused < used; ++iused) {
        SObjectiveRuntimeData &obj = objectives.GetValue(iused);
        if (obj.fixed.type != ePrimary || obj.flags.False(0x10) || obj.fixed.flags.False(4))
            continue;
        if (obj.fixed.flags.True(0x800) && obj.flags.False(0x400))
            continue;
        unsigned int needssort = 0;
        if (!sortedobjs.Full()) {
            sortedobjs.Grow(&obj);
            needssort = 1;
        } else if (sortfun(&obj, sortedobjs[lastidx]) != 0) {
            sortedobjs[lastidx] = &obj;
            needssort = 1;
        }
        if (needssort)
            sortedobjs.Sort(sortfun);
    }
    if (primaryidx >= sortedobjs.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No primary objective with index %llu!", primaryidx); } while (0);
        return kEmptySymbol;
    }
    return sortedobjs[primaryidx]->fixed.name;
}
}

namespace NRadEngine {
CSymbol64 NRadGame::CR14ObjectiveTrackerCS::ActiveArmComputerSecondaryObjectiveByIndex(unsigned __int64 primaryidx, unsigned __int64 secondaryidx) const
{
    CSymbol64 primaryname = ActiveArmComputerPrimaryObjectiveByIndex(primaryidx);
    if (primaryname == kEmptySymbol)
        return kEmptySymbol;
    CFixedTable16<SObjectiveRuntimeData *> sortedobjs;
    static const unsigned __int64 lastidx = sortedobjs.Max() - 1;
    auto compare = [](const SObjectiveRuntimeData *l, const SObjectiveRuntimeData *r) -> __int64 {
        __int64 cmp = CompareSimpleTypes<unsigned int, unsigned int>::Compare(l->fixed.uipriority, r->fixed.uipriority);
        if (cmp != 0)
            return -cmp;
        return CompareSimpleTypes<float, float>::Compare(l->becameactivetime, r->becameactivetime);
    };
    for (unsigned __int64 iused = 0, used = objectives.Used(); iused < used; ++iused) {
        SObjectiveRuntimeData &obj = objectives.GetValue(iused);
        if (obj.fixed.type != eSecondary || obj.fixed.parentprimary != primaryname || obj.fixed.flags.False(4) || obj.flags.False(0x10))
            continue;
        if (obj.fixed.flags.True(0x800) && obj.flags.False(0x400))
            continue;
        unsigned int needssort = 0;
        if (!sortedobjs.Full()) {
            sortedobjs.Grow(&obj);
            needssort = 1;
        } else if (compare(&obj, sortedobjs[lastidx]) != 0) {
            sortedobjs[lastidx] = &obj;
            needssort = 1;
        }
        if (needssort)
            sortedobjs.Sort(compare);
    }
    if (secondaryidx >= sortedobjs.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No secondary objective with index %llu!", secondaryidx); } while (0);
        return kEmptySymbol;
    }
    return sortedobjs[secondaryidx]->fixed.name;
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::FillExpression(SExpressionData &output, CSymbol64 objname) const
{
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(objname, (unsigned __int64)-1, obj)) {
        output.name = objname;
        output.title = obj->title.Ascii();
        output.description = obj->description.Ascii();
        if (obj->fixed.type == ePrimary)
            output.numsecondaries = NumActiveArmComputerSecondariesForPrimary(*obj);
        output.complete = obj->flags.True(1);
        output.active = obj->flags.True(0x10);
        output.markervisible = obj->flags.True(0x100);
        output.completedependenciescomplete = obj->flags.True(0x2000);
        output.uiviewed = obj->flags.True(0x40);
        output.uivisible = obj->flags.True(0x10) && obj->fixed.flags.True(4);
        if (output.markervisible)
            output.markerposition = MarkerPosition(*obj);
    } else {
        output = {kEmptySymbol, "", "", 0, 0, 0, 0, 0, 0, 0, C3Vector::zero, SPad<4>(0)};
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::FillArmComputerPrimaryByIndexExpression(SExpressionData &output, unsigned __int64 primaryidx) const {
    CSymbol64 objectivename = ActiveArmComputerPrimaryObjectiveByIndex(primaryidx);
    FillExpression(output, objectivename);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::FillArmComputerSecondaryByIndexExpression(SExpressionData &output, unsigned __int64 primaryidx, unsigned __int64 secondaryidx) const {
    CSymbol64 objectivename = ActiveArmComputerSecondaryObjectiveByIndex(primaryidx, secondaryidx);
    FillExpression(output, objectivename);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::FillCinExpression(SCinExpressionData &output, CSymbol64 objname) const {
    const SObjectiveRuntimeData *obj = nullptr;
    output = { 0, 0, 0 };
    if (Objective(objname, (unsigned __int64)-1, obj) && obj->fixed.type == eCinematic) {
        output.complete = obj->flags.True(1);
        output.playing = obj->flags.True(0x8000) && !output.complete;
        output.everplayed = obj->flags.True(0x8000);
        output.interrupting = obj->flags.True(0x40000);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14ObjectiveTrackerCS::TimesNagged(CSymbol64 objname) const {
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(objname, (unsigned __int64)-1, obj))
        return obj->nagcount;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14ObjectiveTrackerCS::TimeSinceNag(CSymbol64 objname) const
{
    const SObjectiveRuntimeData* obj = 0;
    if (Objective(objname, (unsigned __int64)-1, obj))
    {
        float r = CMath::Max(obj->lastnagtime, obj->becameactivetime);
        float currenttime = GameSpaceClock()->TotalTimeSeconds();
        return currenttime - r;
    }
    return 0.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::CinObjectiveShouldPlay(CSymbol64 name) const {
    const SObjectiveRuntimeData *obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj)) {
        if (obj->fixed.type == eCinematic || obj->flags.True(0x800))
            return obj->flags.True(0x8000) && obj->flags.False(1) && obj->numcinobjectivefinalizefinished == 0;
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CinObjectiveShouldPlayNode called on non-cin objective %s.", name.String()); } while (0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::CinObjectiveAllEntriesFinishedPlay(CSymbol64 name) const {
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, (unsigned __int64)-1, obj)) {
        if (obj->fixed.type == eCinematic) {
            RAD_ASSERT(obj->numcinobjectiveactiveentries > 0);
            return obj->numcinobjectiveplayfinished >= obj->numcinobjectiveactiveentries;
        }
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CinObjectiveAllEntriesFinishedPlay called on non-cin objective %s.", name.String()); } while (0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::CinObjectiveShouldInterrupt(CSymbol64 objective) const {
    const SObjectiveRuntimeData *obj = 0;
    if (Objective(objective, (unsigned __int64)-1, obj)) {
        if (obj->fixed.type == eCinematic)
            return obj->flags.True(0x40000);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CinObjectiveShouldInterruptNode called on non-cin objective %s.", objective.String()); } while (0);
    }
    return 0;
}
}}

namespace NRadEngine {
unsigned __int64 NRadEngine::NRadGame::CR14ObjectiveTrackerCS::NumActivePrimaryObjectives(NRadEngine::SCompactPoolHandle comp) const
{
    unsigned __int64 count = 0;
    for (unsigned __int64 iused = 0; iused < objectives.Used(); ++iused)
    {
        const SObjectiveRuntimeData & objective = objectives.GetValue(iused);
        if (objective.fixed.type != ePrimary)
            continue;
        if (objective.flags.False(0x10))
            continue;
        if (objective.fixed.flags.False(4))
            continue;
        if (objective.fixed.flags.True(0x800) && objective.flags.False(0x400))
            continue;
        ++count;
    }
    return count;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::IncreaseTimesNagged(CSymbol64 name)
{
    SObjectiveRuntimeData* obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj))
    {
        ++obj->nagcount;
        obj->lastnagtime = GameSpaceClock()->TotalTimeSeconds();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::AddObjectiveToList(unsigned __int64& currenthead, CSymbol64 objname)
{
    if (objname == kEmptySymbol)
        return;
    if (firstfreeobjective < objectivelists.Max())
    {
        unsigned __int64 newhead = firstfreeobjective++;
        objectivelists.Grow();
        SObjectiveListEntry& listentry = objectivelists[newhead];
        listentry.name = objname;
        listentry.next = currenthead;
        currenthead = newhead;
    }
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective lists pool out of memory! Please contact a programmer."); } while (0);
}
}}

namespace NRadEngine {

void NRadGame::CR14ObjectiveTrackerCS::AddDependant(CSymbol64 dependency, CSymbol64 dependant)
{
    unsigned __int64 depidx = objectives.FindKey(dependency);
    if (depidx != (unsigned __int64)-1) {
        AddObjectiveToList(objectives.GetValue(depidx).dependantshead, dependant);
    } else if (objectives.Used() == objectives.Allocated()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective '%s' has to register dependant '%s', but objectives buffer is full!", dependency.String(), dependant.String()); } while (0);
    } else {
        SObjectiveRuntimeData *depobj;
        if (GetOrCreateObjective(dependency, (unsigned __int64)-1, depobj))
            AddObjectiveToList(depobj->dependantshead, dependant);
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not find or create objective '%s' as dependency of '%s'!", dependency.String(), dependant.String()); } while (0);
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::AddInterruptibleCin(CSymbol64 objective, CSymbol64 cin)
{
    SObjectiveRuntimeData *data;
    if (!GetOrCreateObjective(objective, (unsigned __int64)-1, data)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not find or create objective %s! Buffer is probably full.", objective.String()); } while (0);
        return;
    }
    AddObjectiveToList(data->interruptiblecinshead, cin);
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14ObjectiveTrackerCS::RegisterObjective(const SObjectiveFixedData& fixeddata, const char* title, const char* description,
    const CFixedTable<CSymbol64,10>& completedependencies, const CFixedTable<CSymbol64,10>& activerequirescomplete, const CFixedTable<CSymbol64,11>& activerequiresactive)
{
    unsigned __int64 idx = objectives.FindKey(fixeddata.name);
    SObjectiveRuntimeData* regobj;
    if (idx == (unsigned __int64)-1)
    {
        if (objectives.Used() < objectives.Allocated())
        {
            objectives.AddKeySorted(fixeddata.name);
            idx = objectives.FindKey(fixeddata.name);
            regobj = &objectives.GetValue(idx);
        }
        else
        {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to register objective %s, but buffer is full!", fixeddata.name.String()); } while (0);
            return;
        }
    }
    else
    {
        regobj = &objectives.GetValue(idx);
        if (regobj->flags.False(0x800))
            return;
    }

    regobj->fixed = fixeddata;
    regobj->title = CFixedStringT<128>(title);
    regobj->description = CFixedStringT<128>(description);
    for (unsigned __int64 i = 0, used = completedependencies.Used(); i < used; ++i)
        AddObjectiveToList(regobj->completedependencieshead, completedependencies[i]);
    for (unsigned __int64 i = 0, used = activerequirescomplete.Used(); i < used; ++i)
        AddObjectiveToList(regobj->activerequirescompletehead, activerequirescomplete[i]);
    for (unsigned __int64 i = 0, used = activerequiresactive.Used(); i < used; ++i)
        AddObjectiveToList(regobj->activerequiresactivehead, activerequiresactive[i]);

    if (fixeddata.flags.True(4) && regobj->title.Length() == 0)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective %s is non-hidden but has no Title!", fixeddata.name.String()); } while (0);
    if (fixeddata.type == eSecondary && fixeddata.parentprimary == kEmptySymbol)
    {
        regobj->fixed.type = ePrimary;
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective %s set as Secondary but has no Primary set! Treating as Primary.", fixeddata.name.String()); } while (0);
    }
    regobj->flags = 0;
    if (fixeddata.flags.True(0x200))
        regobj->flags.Set(0x200, 0);
    regobj->flags.Clear(0x800, 0);

    for (unsigned __int64 i = 0, used = completedependencies.Used(); i < used; ++i)
        AddDependant(completedependencies[i], fixeddata.name);
    for (unsigned __int64 i = 0, used = activerequirescomplete.Used(); i < used; ++i)
        AddDependant(activerequirescomplete[i], fixeddata.name);
    for (unsigned __int64 i = 0, used = activerequiresactive.Used(); i < used; ++i)
        AddDependant(activerequiresactive[i], fixeddata.name);

    if (fixeddata.parentprimary != kEmptySymbol)
    {
        unsigned __int64 priidx = objectives.FindKey(fixeddata.parentprimary);
        if (priidx != (unsigned __int64)-1)
            AddObjectiveToList(objectives.GetValue(priidx).secondarieshead, fixeddata.name);
        else if (objectives.Used() < objectives.Allocated())
        {
            objectives.AddKeySorted(fixeddata.parentprimary);
            priidx = objectives.FindKey(fixeddata.parentprimary);
            SObjectiveRuntimeData& priobj = objectives.GetValue(priidx);
            priobj.flags = 0x800;
            AddObjectiveToList(priobj.secondarieshead, fixeddata.name);
        }
        else
        {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Objective %s has to register parent %s, but objectives buffer is full!", fixeddata.name.String(), fixeddata.parentprimary.String()); } while (0);
            return;
        }
    }
    if (!updateset.Contains(fixeddata.name))
    {
        updateset.Add(fixeddata.name);
        UpdateObjective(fixeddata.name, 0);
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::RegisterCinematicObjective(CSymbol64 name, unsigned int playrequiresnode, unsigned int playrequiresexpression, CFixedTable<CSymbol64,10> playdependencies, unsigned int nodecaninterrupt, CFixedTable<CSymbol64,10> interruptobjs)
{
    SObjectiveFixedData fixeddata;
    fixeddata.name = name;
    fixeddata.type = eCinematic;
    fixeddata.flags.SetTo(0x2000, playrequiresnode, 0);
    fixeddata.flags.SetTo(0x4000, playrequiresexpression, 0);
    fixeddata.flags.SetTo(0x1000, playdependencies.Used() > 0, 0);
    fixeddata.flags.SetTo(0x8000, nodecaninterrupt, 0);
    SObjectiveRuntimeData *regobj;
    if (!GetOrCreateObjective(fixeddata.name, (unsigned __int64)-1, regobj))
        return;
    if (regobj->flags.False(0x800))
        return;
    regobj->fixed = fixeddata;
    for (unsigned __int64 i = 0, used = playdependencies.Used(); i < used; ++i)
        AddObjectiveToList(regobj->playdependencieshead, playdependencies[i]);
    for (unsigned __int64 i = 0, used = interruptobjs.Used(); i < used; ++i)
        AddObjectiveToList(regobj->interruptobjectiveshead, interruptobjs[i]);
    regobj->flags.Clear(0x800, 0);
    for (unsigned __int64 i = 0, used = playdependencies.Used(); i < used; ++i)
        AddDependant(playdependencies[i], fixeddata.name);
    for (unsigned __int64 i = 0, used = interruptobjs.Used(); i < used; ++i) {
        AddDependant(interruptobjs[i], fixeddata.name);
        AddInterruptibleCin(interruptobjs[i], fixeddata.name);
    }
    if (!updateset.Contains(name)) {
        updateset.Add(name);
        UpdateObjective(name, 0);
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int ObjectiveLoaded(const CR14ObjectiveTrackerCS::SObjectiveRuntimeData& obj, float time)
{
    if (time - obj.lastlivetime > 1.0f)
        return 0;
    return 1;
}
}}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::UpdateObjectiveExpression(CSymbol64 name, unsigned int expressionresult)
{
    unsigned __int64 idx = objectives.FindKey(name);
    if (idx != (unsigned __int64)-1) {
        SObjectiveRuntimeData &obj = objectives.GetValue(idx);
        unsigned int needsupdate = 0;
        if (obj.fixed.type == ePrimary || obj.fixed.type == eSecondary) {
            if (obj.flags.True(4) != expressionresult) {
                obj.flags.SetTo(4, expressionresult, 0);
                needsupdate = 1;
            }
        } else if (obj.fixed.type == eCinematic) {
            if (obj.flags.True(0x20000) != expressionresult) {
                obj.flags.SetTo(0x20000, expressionresult, 0);
                needsupdate = 1;
            }
        }
        float totaltimeseconds = GameSpaceClock()->TotalTimeSeconds();
        if (!ObjectiveLoaded(obj, totaltimeseconds))
            needsupdate = 1;
        obj.lastlivetime = totaltimeseconds;
        if (needsupdate)
            ScheduleUpdateObjective(obj.fixed.name);
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::ListEmpty(unsigned __int64 head)
{
    return head == (unsigned __int64)-1;
}
}}

namespace NRadEngine {

unsigned int NRadGame::CR14ObjectiveTrackerCS::ListActive(unsigned __int64 listhead)
{
    unsigned int active = 1;
    unsigned __int64 nextlistentry = listhead;
    while (nextlistentry != (unsigned __int64)-1) {
        SObjectiveListEntry &entry = objectivelists[nextlistentry];
        if (!ObjectiveActive(entry.name, (unsigned __int64)-1)) {
            active = 0;
            break;
        }
        nextlistentry = entry.next;
    }
    return active;
}
}

namespace NRadEngine {

unsigned int NRadGame::CR14ObjectiveTrackerCS::ListComplete(unsigned __int64 listhead)
{
    unsigned int complete = 1;
    unsigned __int64 nextlistentry = listhead;
    while (nextlistentry != (unsigned __int64)-1) {
        SObjectiveListEntry &entry = objectivelists[nextlistentry];
        if (!ObjectiveComplete(entry.name, (unsigned __int64)-1)) {
            complete = 0;
            break;
        }
        nextlistentry = entry.next;
    }
    return complete;
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::CinPlaying(CSymbol64 name)
{
    const SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, (unsigned __int64)-1, obj)) {
        RAD_ASSERT(obj->fixed.type == eCinematic);
        if (obj->flags.True(0x8000) && obj->flags.False(1))
            return 1;
    }
    return 0;
}

unsigned int CR14ObjectiveTrackerCS::AnyCinsPlaying(unsigned __int64 listhead)
{
    unsigned __int64 nextlistentry = listhead;
    while (nextlistentry != (unsigned __int64)-1) {
        const SObjectiveListEntry &entry = objectivelists[nextlistentry];
        if (CinPlaying(entry.name))
            return 1;
        nextlistentry = entry.next;
    }
    return 0;
}
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::InterruptCins(unsigned __int64 listhead)
{
    unsigned __int64 nextlistentry = listhead;
    while (nextlistentry != (unsigned __int64)-1) {
        SObjectiveListEntry &entry = objectivelists[nextlistentry];
        SObjectiveRuntimeData *obj = nullptr;
        if (Objective(entry.name, (unsigned __int64)-1, obj))
            obj->flags.Set(0x40000, 0);
        nextlistentry = entry.next;
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::CompleteDependenciesComplete(SObjectiveRuntimeData& obj)
{
    return ListComplete(obj.completedependencieshead);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ObjectiveTrackerCS::ActiveDependenciesComplete(SObjectiveRuntimeData& obj)
{
    return ListComplete(obj.activerequirescompletehead) && ListActive(obj.activerequiresactivehead);
}
}}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::ScheduleUpdateObjective(CSymbol64 name)
{
    if (!updateset.Contains(name)) {
        if (!updatequeue.Full()) {
            updatequeue.Enqueue(name);
            if (!updateset.Full())
                updateset.Add(name);
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to queue more than %llu objectives for update. Need to increase queue size or determine there is so much propagation in one frame.", updatequeue.MaxSize()); } while (0);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::ScheduleUpdateList(unsigned __int64 listhead)
{
    unsigned __int64 nextlistentry = listhead;
    while (nextlistentry != (unsigned __int64)-1) {
        SObjectiveListEntry &entry = objectivelists[nextlistentry];
        ScheduleUpdateObjective(entry.name);
        nextlistentry = entry.next;
    }
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14ObjectiveTrackerCS::UpdateCinematicObjective(SObjectiveRuntimeData &obj, unsigned int emitdelegates)
{
    const SObjectiveFixedData &fixed = obj.fixed;
    unsigned int dirty = 0;
    unsigned int complete = obj.flags.True(1);
    if (!complete) {
        unsigned int newlycomplete = 1;
        if (newlycomplete)
            newlycomplete = obj.flags.True(2);
        if (newlycomplete != complete) {
            obj.flags.SetTo(1, newlycomplete, 0);
            dirty = 1;
        }
    }
    unsigned int wasplay = obj.flags.True(0x8000);
    if (!wasplay) {
        unsigned int shouldplay = 1;
        if (shouldplay && fixed.flags.True(0x2000))
            shouldplay = obj.flags.True(0x10000);
        if (shouldplay && fixed.flags.True(0x4000))
            shouldplay = obj.flags.True(0x20000);
        if (shouldplay && fixed.flags.True(0x1000))
            shouldplay = ListComplete(obj.playdependencieshead);
        if (shouldplay && !ListEmpty(obj.interruptiblecinshead)) {
            const unsigned int cinsneedinterruption = AnyCinsPlaying(obj.interruptiblecinshead);
            if (cinsneedinterruption) {
                InterruptCins(obj.interruptiblecinshead);
                shouldplay = 0;
            }
        }
        if (shouldplay != wasplay) {
            dirty = 1;
            obj.flags.SetTo(0x8000, shouldplay, 0);
            if (shouldplay && obj.numcinobjectivependingentries == 0)
                obj.flags.SetTo(1, 1, 0);
        }
    }
    unsigned int wasinterrupt = obj.flags.True(0x40000);
    if (!wasinterrupt) {
        unsigned int shouldinterrupt = 0;
        if (!shouldinterrupt && fixed.flags.True(0x8000))
            shouldinterrupt = obj.flags.True(0x80000);
        if (shouldinterrupt != wasinterrupt)
            obj.flags.SetTo(0x40000, shouldinterrupt, 0);
    }
    return dirty;
}
}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14ObjectiveTrackerCS::UpdateGameplayObjective(SObjectiveRuntimeData& obj, unsigned int emitdelegates)
{
    const SObjectiveFixedData& fixed = obj.fixed;

    unsigned int retired = obj.flags.True(0x1000);
    if (!ObjectiveLoaded(obj, GameSpaceMT()->Clock()->TotalTimeSeconds()) && !retired)
        return 0;

    unsigned int dirty = 0;
    if (!retired && fixed.type == eSecondary && fixed.parentprimary != kEmptySymbol)
        retired = ObjectiveRetired(fixed.parentprimary);

    obj.flags.SetTo(0x2000, CompleteDependenciesComplete(obj), 0);

    unsigned int complete = obj.flags.True(1);
    if ((!complete || fixed.flags.True(2)) && !retired)
    {
        unsigned int newlycomplete = fixed.flags.True(0x20) || fixed.flags.True(8) || fixed.flags.True(0x10);
        if (newlycomplete && fixed.flags.True(0x20))
            newlycomplete = obj.flags.True(2);
        if (!complete && newlycomplete && fixed.flags.True(0x40))
            newlycomplete = obj.flags.True(0x10);
        if (newlycomplete && fixed.flags.True(8))
            newlycomplete = obj.flags.True(4);
        if (newlycomplete && fixed.flags.True(0x10))
            newlycomplete = obj.flags.True(0x2000);

        if (newlycomplete != obj.flags.True(1))
        {
            dirty = 1;
            obj.flags.SetTo(1, newlycomplete, 0);
            if (newlycomplete && obj.flags.False(8))
            {
                obj.flags.Set(8, 0);
                if (emitdelegates)
                {
                    EmitCompleteFirstTime(fixed.name);
                    if (obj.flags.True(0x10))
                        EmitCompleteWhileActiveFirstTime(fixed.name);
                }
            }
            if (emitdelegates)
            {
                if (newlycomplete)
                {
                    EmitComplete(fixed.name);
                    if (obj.flags.True(0x10))
                        EmitCompleteWhileActive(fixed.name);
                }
                else
                {
                    EmitUncomplete(fixed.name);
                }
            }
        }
        complete = newlycomplete;
    }

    unsigned int active = fixed.flags.True(0x80) || !ListEmpty(obj.activerequirescompletehead) || !ListEmpty(obj.activerequiresactivehead);
    active = active && !retired;
    active = active && !complete;
    if (active && fixed.flags.True(0x80))
        active = obj.flags.True(0x20);
    if (active)
        active = ActiveDependenciesComplete(obj);
    if (active)
    {
        unsigned __int64 cinshead = obj.interruptiblecinshead;
        unsigned int cinsneedinterruption = !ListEmpty(cinshead) && AnyCinsPlaying(cinshead);
        if (cinsneedinterruption)
        {
            InterruptCins(cinshead);
            active = 0;
        }
    }

    if (active != obj.flags.True(0x10))
    {
        dirty = 1;
        obj.flags.SetTo(0x10, active, 0);
        if (active)
        {
            obj.becameactivetime = GameSpaceMT()->Clock()->TotalTimeSeconds();
            if (emitdelegates)
                EmitBecameActive(fixed.name);
            if (activeobjectives.Used() != 64)
                activeobjectives.Grow(fixed.name);
            else
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "More than %d objectives active, please bump max or reduce the number of concurrently active objectives", 64); } while (0);
        }
        else
        {
            obj.becameactivetime = std::numeric_limits<float>::infinity();
            unsigned __int64 coidx = (unsigned __int64)-1;
            for (unsigned __int64 i = 0, used = activeobjectives.Used(); i < used; ++i)
            {
                if (activeobjectives[i] == fixed.name)
                {
                    coidx = i;
                    break;
                }
            }
            if (coidx != (unsigned __int64)-1)
                activeobjectives.Remove(coidx);
        }
    }

    unsigned int markervisible = 1;
    if (retired)
    {
        markervisible = 0;
    }
    else if (fixed.type == ePrimary)
    {
        markervisible = obj.flags.True(0x200);
    }
    else if (fixed.type == eSecondary)
    {
        SObjectiveRuntimeData* parentobj;
        if (Objective(fixed.parentprimary, (unsigned __int64)-1, parentobj))
            markervisible = parentobj->flags.True(0x200);
    }
    markervisible = markervisible && !complete;
    if (markervisible && fixed.flags.True(0x400))
        markervisible = obj.flags.True(0x10);

    if (markervisible != obj.flags.True(0x100))
    {
        obj.flags.SetTo(0x100, markervisible, 0);
        dirty |= fixed.type == ePrimary;
        if (markervisible)
        {
            if (!visiblemarkers.Full())
                visiblemarkers.Add(fixed.name);
            else
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Tried to make more than %i markers visible at once! Please  turn on fewer markers or contact a programmer.", 16); } while (0);
        }
        else
        {
            visiblemarkers.FindAndRemove(fixed.name);
        }
    }
    return dirty;
}

}}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::UpdateObjective(CSymbol64 name, unsigned int emitdelegates)
{
    unsigned __int64 idx;
    if (!objectives.FindKey(name, idx)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to update objective %s that does not exist! Is this objective in a level that has not been loaded?", name.String()); } while (0);
        return;
    }
    SObjectiveRuntimeData &obj = objectives.GetValue(idx);
    unsigned int dirty = 0;
    if (obj.flags.False(0x800)) {
        if (obj.fixed.type == ePrimary || obj.fixed.type == eSecondary)
            dirty = UpdateGameplayObjective(obj, emitdelegates);
        else if (obj.fixed.type == eCinematic)
            dirty = UpdateCinematicObjective(obj, emitdelegates);
        if (dirty) {
            ScheduleUpdateList(obj.interruptiblecinshead);
            ScheduleUpdateList(obj.completedependencieshead);
            ScheduleUpdateList(obj.activerequirescompletehead);
            ScheduleUpdateList(obj.activerequiresactivehead);
            ScheduleUpdateList(obj.dependantshead);
            ScheduleUpdateList(obj.secondarieshead);
            ScheduleUpdateList(obj.playdependencieshead);
            ScheduleUpdateList(obj.interruptobjectiveshead);
        }
    }
    updateset.FindAndRemove(name);
    if (dirty && obj.fixed.flags.True(0x40))
        ScheduleUpdateObjective(name);
}
}

namespace NRadEngine {

void NRadGame::CR14ObjectiveTrackerCS::Update()
{
    objectives.Prepare();
    CSymbol64 lastmarkertoggled = objui.MarkerToggledObjective();
    if (lastmarkertoggled != kEmptySymbol) {
        SetMarkerVisible(lastmarkertoggled, (unsigned __int64)-1, !MarkerVisible(lastmarkertoggled, (unsigned __int64)-1));
        ScheduleUpdateObjective(lastmarkertoggled);
    }
    while (!updatequeue.IsEmpty()) {
        CSymbol64 toupdate((__int64)-1);
        updatequeue.Dequeue(toupdate);
        UpdateObjective(toupdate, 1);
    }
    for (unsigned __int64 i = 0; i < visiblemarkers.Used(); ++i) {
        CSymbol64 objname = visiblemarkers[i];
        unsigned __int64 objidx = objectives.FindKey(objname);
        SObjectiveRuntimeData &obj = objectives.GetValue(objidx);
        if (!obj.markertargetxf.Valid())
            continue;
        CR14ObjectiveTrackerUI::SMarkerUIData uidata;
        uidata.objname = objname;
        uidata.worldpos = MarkerPosition(obj);
        uidata.mindist = std::numeric_limits<float>::infinity();
        uidata.maxdist = std::numeric_limits<float>::infinity();
        if (obj.fixed.type == ePrimary) {
            uidata.disttestpos = uidata.worldpos;
            float markerrange = obj.fixed.markerlodrange;
            if (markerrange != std::numeric_limits<float>::infinity())
                uidata.mindist = markerrange;
        } else if (obj.fixed.type == eSecondary) {
            SObjectiveRuntimeData *parentobj;
            if (Objective(obj.fixed.parentprimary, (unsigned __int64)-1, parentobj)) {
                uidata.disttestpos = MarkerPosition(*parentobj);
                float markerrange = parentobj->fixed.markerlodrange;
                if (markerrange != std::numeric_limits<float>::infinity())
                    uidata.maxdist = markerrange;
            }
        }
        objui.DrawObjectiveMarker(uidata);
    }
    CSymbol64 lastviewedobjective = objui.CurrentlyViewedName();
    if (lastviewedobjective != kEmptySymbol) {
        unsigned __int64 objidx = objectives.FindKey(lastviewedobjective);
        SObjectiveRuntimeData &obj = objectives.GetValue(objidx);
        obj.flags.Set(0x40, 0);
    }
    CFixedTable<CR14ObjectiveTrackerUI::SCompUIData,64> uidatas;
    for (unsigned __int64 i = 0, used = activeobjectives.Used(); i < used; ++i) {
        unsigned __int64 objidx = objectives.FindKey(activeobjectives[i]);
        SObjectiveRuntimeData &obj = objectives.GetValue(objidx);
        const SObjectiveFixedData &fixed = obj.fixed;
        if (fixed.flags.False(4))
            continue;
        if (fixed.flags.True(0x800) && obj.flags.False(0x400))
            continue;
        uidatas.Grow();
        const CSymbol64 &uiparentname = obj.fixed.type == eSecondary ? obj.fixed.parentprimary : kEmptySymbol;
        uidatas.GetLast() = {obj.fixed.name, uiparentname, obj.title.Ascii(), obj.description.Ascii(), obj.flags.True(0x40)};
    }
    objui.DrawCompObjectives(uidatas);
    unsigned int uidirty;
    {
        CR14ObjectiveTrackerUI::SUIUpdateResults uiresults = objui.Update();
        uidirty = uiresults.uidirty;
    }
    if (uidirty) {
        SActor player((unsigned short)0xffff);
        if (gamespace->ActorMT(CR14Utils::kActorIDPlayer, gamespace, player))
            gamespace->SendComponentEventGlobal(RAD_SYM("delegate_UIObjectivesChanged"), player, kEmptySymbol);
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::CompleteNode(CSymbol64 name,unsigned __int64 legacyid) { SObjectiveRuntimeData* obj=nullptr; if(Objective(name,legacyid,obj) && obj->flags.False(2)) { auto& objective=*obj; objective.flags.Set(2); ScheduleUpdateObjective(objective.fixed.name); } }
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::UncompleteNode(CSymbol64 objective, unsigned __int64 index) {
    SObjectiveRuntimeData *data = 0;
    if (Objective(objective, index, data)) {
        SObjectiveRuntimeData &rt = *data;
        if (rt.fixed.flags.False(2))
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Used R14SetObjectiveUncompleteNode on objective %s, but it is not set to be reversible! This node will have no effect.", objective.String()); } while (0);
        if (rt.flags.True(2)) {
            rt.flags.Clear(2);
            ScheduleUpdateObjective(rt.fixed.name);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::SetActiveNode(CSymbol64 name,unsigned __int64 legacyid) { SObjectiveRuntimeData* obj=nullptr; if(Objective(name,legacyid,obj) && obj->flags.False(32)) { auto& objective=*obj; objective.flags.Set(32); ScheduleUpdateObjective(objective.fixed.name); } }
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::SetInactiveNode(CSymbol64 name)
{
    SObjectiveRuntimeData* obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj) && obj->flags.True(0x20))
    {
        obj->flags.Clear(0x20);
        ScheduleUpdateObjective(obj->fixed.name);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::RetireNode(CSymbol64 name, unsigned int complete) {
    SObjectiveRuntimeData* obj = 0;
    if (GetOrCreateObjective(name, (unsigned __int64)-1, obj) && obj->flags.False(0x1000)) {
        obj->flags.Set(0x1000);
        if (obj->flags.False(0x800))
            ScheduleUpdateObjective(obj->fixed.name);
        if (complete) {
            obj->flags.Set(1);
            ScheduleUpdateList(obj->dependantshead);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::AllowInArmComputerNode(CSymbol64 objective, unsigned int allow) {
    SObjectiveRuntimeData *obj = 0;
    if (Objective(objective, (unsigned __int64)-1, obj) && obj->flags.True(0x400) != allow)
        obj->flags.SetTo(0x400, allow);
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14ObjectiveTrackerCS::ReportCinObjectiveCompleteNode(CSymbol64 name)
{
    SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, (unsigned __int64)-1, obj)) {
        if (obj->fixed.type == eCinematic) {
            obj->flags.Set(2);
            ScheduleUpdateObjective(name);
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "ReportCinObjectiveCompleteNode called on non-cin objective %s.",
                                name.String()); } while (0);
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "ReportCinObjectiveCompleteNode called on non-existant objective %s. This should never happen, are you using this node manually?",
                            name.String()); } while (0);
    }
}

}
}

namespace NRadEngine {
namespace NRadGame {

void CR14ObjectiveTrackerCS::PlayCinObjectiveNode(CSymbol64 name)
{
    SObjectiveRuntimeData * obj = 0;
    if (!Objective(name, -1, obj))
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "PlayCinObjective called on non-existant objective %s.", name.String()); } while (0);
        return;
    }
    if (obj->fixed.type != eCinematic)
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "PlayCinObjective called on non-cin objective %s.", name.String()); } while (0);
        return;
    }
    if (obj->fixed.flags.False(0x2000))
    {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "PlayCinObjective on objective %s that doesn't have PlayRequiresNode checked.", name.String()); } while (0);
        return;
    }
    obj->flags.Set(0x10000);
    ScheduleUpdateObjective(name);
}

}
}

namespace NRadEngine {

namespace NRadGame {

void CR14ObjectiveTrackerCS::InterruptCinObjectiveNode(CSymbol64 name)
{
    SObjectiveRuntimeData *obj = 0;
    if (!Objective(name, (unsigned __int64)-1, obj)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "InterruptCinObjective called on non-existant objective %s.", name.String()); } while (0);
        return;
    }
    if (obj->fixed.type != eCinematic) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "InterruptCinObjective called on non-cin objective %s.", name.String()); } while (0);
        return;
    }
    if (obj->fixed.flags.False(0x8000)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "InterruptCinObjective on objective %s that doesn't have NodeCanInterrupt checked.", name.String()); } while (0);
        return;
    }
    obj->flags.Set(0x80000);
    ScheduleUpdateObjective(name);
}

}

}

namespace NRadEngine {
namespace NRadGame {

void CR14ObjectiveTrackerCS::ResetCinObjectiveNode(CSymbol64 name)
{
    SObjectiveRuntimeData *obj = 0;
    if (!Objective(name, (unsigned __int64)-1, obj))
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ResetCinObjectiveNode called on non-existant objective %s.", name.String()); } while (0);
        return;
    }
    if (obj->fixed.type != eCinematic)
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ResetCinObjectiveNode called on non-cin objective %s.", name.String()); } while (0);
        return;
    }
    obj->flags.Clear(0x00000001 | 0x00000002 | 0x00008000 | 0x00010000 | 0x00040000 | 0x00080000, 0);
    obj->numcinobjectivependingentries = 0;
    obj->numcinobjectiveactiveentries = 0;
    obj->numcinobjectiveplayfinished = 0;
    obj->numcinobjectivefinalizefinished = 0;
    ScheduleUpdateObjective(name);
}

}
}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::SetTitleNode(CSymbol64 name, CFixedStringT<64> newtitle)
{
    SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, (unsigned __int64)-1, obj))
    {
        SObjectiveRuntimeData &o = *obj;
        o.title.FillWithZeros();
        o.title.Append(newtitle.Ascii());
    }
}
}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SetDescriptionNode(::NRadEngine::CSymbol64 name, ::NRadEngine::CFixedStringT<64> newdescription)
{
    SObjectiveRuntimeData *obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj))
    {
        ::NRadEngine::CFixedStringT<128> &description = obj->description;
        description.FillWithZeros();
        description.Append(newdescription.Ascii());
    }
}
}

namespace NRadEngine {
namespace NRadGame {

void CR14ObjectiveTrackerCS::AddCinObjectiveEntryNode(CSymbol64 name)
{
    SObjectiveRuntimeData* obj = nullptr;
    if (GetOrCreateObjective(name, ~0ull, obj)) {
        if (obj->fixed.type != eCinematic && !obj->flags.True(0x800)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "AddCinObjectiveEntryNode called on non-cin objective %s.", name.String()); } while (0);
        } else {
            obj->numcinobjectivependingentries++;
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "AddCinObjectiveEntryNode called on non-existant objective %s. This should never happen, are you using this node manually?", name.String()); } while (0);
    }
}

}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ObjectiveTrackerCS::ReportCinPlayStartedNode(CSymbol64 name) {
    SObjectiveRuntimeData * obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj)) {
        if (obj->fixed.type == eCinematic) {
            obj->numcinobjectiveactiveentries++;
            obj->numcinobjectivependingentries--;
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ReportCinPlayStartedNode called on non-cin objective %s.", name.String()); } while (0);
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ReportCinPlayStartedNode called on non-existant objective %s. This should never happen, are you using this node manually?", name.String()); } while (0);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14ObjectiveTrackerCS::ReportCinPlayFinishedNode(CSymbol64 name)
{
    SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, 0xffffffffffffffffull, obj)) {
        if (obj->fixed.type == eCinematic) {
            obj->numcinobjectiveplayfinished++;
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ReportCinPlayFinishedNode called on non-cin objective %s.", name.String()); } while (0);
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ReportCinPlayFinishedNode called on non-existant objective %s. This should never happen, are you using this node manually?", name.String()); } while (0);
    }
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14ObjectiveTrackerCS::ReportCinFinalizeFinishedNode(CSymbol64 name)
{
    SObjectiveRuntimeData* obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj))
    {
        if (obj->fixed.type == eCinematic)
        {
            if (++obj->numcinobjectivefinalizefinished >= obj->numcinobjectiveactiveentries)
            {
                obj->flags.Set(2);
                ScheduleUpdateObjective(name);
            }
        }
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ReportCinFinalizeFinishedNode called on non-cin objective %s.", name.String()); } while (0);
    }
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
            "ReportCinFinalizeFinishedNode called on non-existant objective %s. This should never happen, are you using this node manually?", name.String()); } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14ObjectiveTrackerCS::SetUIViewed(::NRadEngine::CSymbol64 name, unsigned int value)
{
    SObjectiveRuntimeData *obj = 0;
    if (Objective(name, (unsigned __int64)-1, obj))
    {
        obj->flags.SetTo(0x40, value, 0);
    }
    else
    {
        do { ::NRadEngine::NWriteLog::WriteLog(::NRadEngine::NWriteLog::eError, 0,
                                          "SetUIViewedNode called on non-existant objective %s.", name.String()); } while (0);
    }
}

}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SetMarker(::NRadEngine::CSymbol64 name, unsigned __int64 legacyid, ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::EMarkerType type, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> targettransform)
{
    SObjectiveRuntimeData * obj = 0;
    if (!Objective(name, legacyid, obj))
        return;

    if (type == eMarkerNone)
    {
        obj->flags.Clear(0x80, 0);
        obj->fixedmarkerworldpos = ::NRadEngine::C3Vector::zero;
        obj->markertargetxf.Invalidate();
    }
    else if (type == eMarkerActorTransform)
    {
        obj->flags.Set(0x80, 0);
        obj->markertargetxf = targettransform;
    }

    ScheduleUpdateObjective(obj->fixed.name);
}
}

namespace NRadEngine {
void NRadGame::CR14ObjectiveTrackerCS::SetMarkerVisible(CSymbol64 name, unsigned __int64 legacyid, unsigned int visible)
{
    SObjectiveRuntimeData *obj = nullptr;
    if (Objective(name, legacyid, obj)) {
        if (obj->flags.True(0x200) != visible) {
            obj->flags.SetTo(0x200, visible, 0);
            ScheduleUpdateObjective(obj->fixed.name);
        }
    }
}
}
