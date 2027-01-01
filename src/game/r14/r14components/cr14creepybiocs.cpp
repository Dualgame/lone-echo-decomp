#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "numerics/c4vector.h"
#include "nodes/ccameranode.h"
#include "engine/libs/components/smeteredcomponentevent.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14game/cr14game.h"
#include "essentials/cglobal.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine { namespace NRadGame {
int SR14CreepyBioCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(activity);
    s.Copy(flags);
    s.Copy(currentstate);
    s.Copy(prevstate);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14CreepyBioCS::InitCreepyBioCI(SR14CreepyBioCI &ci, const SR14CreepyBioCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const CSymbol64 actorname = gamespace->ActorName(cd.lookup.actorid);
    const CSymbol64 curname = cd.lookup.name;
    SCompactPoolHandle hsensor;
    CR14PowerFieldSensorCS::MT *sensorcs;
    FindCompSystemAndPoolHandle(sensorcs, hsensor, gamespace, actorname, curname);
    if (!sensorcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14creepybiocs.cpp", 0x4e,
                                          RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14CreepyBio because couldn't find the  sensor component");
    ci.flags = CFlagsT<unsigned int, 1>(0);
    ci.activity = cd.initialstate;
    ci.sphere = sensorcs->GetSphereData(hsensor);
    ci.dataidx = dataidx;
    ci.prevstate = 1;
    ci.currentstate = 1;
    ci.hself.Set(GetMT(), comphandle);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14CreepyBioCS::EventCB(const SComponentEvent &e)
{
    const CSymbol64 sensoron = CR14PowerFieldSensorCS::kSensorEvents[0];
    const CSymbol64 sensoroff = CR14PowerFieldSensorCS::kSensorEvents[1];
    const CSymbol64 cutactive = RAD_SYM("cut_active");
    const CSymbol64 cutinactive = RAD_SYM("cut_inactive");
    if (e.name == sensoron || e.name == sensoroff || e.name == cutactive || e.name == cutinactive) {
        for (unsigned int i = 0; i < components.numenabled; ++i) {
            SR14CreepyBioCI &ci = components.entries[i];
            const SR14CreepyBioCD::SProperties &cd = (*datatable)[ci.dataidx];
            if (e.actor == gamespace->ActorName(cd.lookup.actorid) && e.component == cd.lookup.name) {
                if (e.name == sensoron) {
                    ci.SetNormalPower(1);
                    if (ci.activity == 1.0f)
                        continue;
                    ci.activity = 1.0f;
                } else if (e.name == sensoroff) {
                    ci.SetNormalPower(0);
                    if (ci.activity == 0.0f || ci.CutterPower())
                        continue;
                    ci.activity = 0.0f;
                } else if (e.name == cutactive) {
                    ci.SetCutterPowerPrev(0);
                    ci.SetCutterPower(1);
                    if (ci.activity == 1.0f)
                        continue;
                    ci.activity = 1.0f;
                } else if (e.name == cutinactive) {
                    ci.SetCutterPowerPrev(1);
                    ci.SetCutterPower(0);
                    if (ci.activity == 0.0f || ci.NormalPower())
                        continue;
                    ci.activity = 0.0f;
                }
                ci.SetSpinUp(1);
                return 0;
            }
        }
    }
    return 0;
}
}
}
namespace NRadEngine {
namespace NRadGame {
int CR14CreepyBioCS::SaveLoadInternal(CGameSaveStream &s)
{
    int erval = SaveLoadComponentInstances(s, components);
    if (erval != 0)
        return erval;
    s.CopyTable(states);
    s.CopyTable(funcparams);
    unsigned __int64 eventcnt = eventbuffer.Used();
    s.Copy(eventcnt);
    if (s.Loading()) {
        eventbuffer.RemoveAll();
        for (unsigned __int64 i = 0; i < eventcnt; ++i) {
            SMeteredComponentEvent event;
            CSymbol64 name(0xffffffffffffffff);
            s.Copy(name);
            s.Copy(event);
            eventbuffer.InsertSorted(name, event);
        }
    } else {
        for (unsigned __int64 i = 0; i < eventcnt; ++i) {
            SMeteredComponentEvent event = eventbuffer.GetValue(i);
            CSymbol64 name = event.name;
            s.Copy(name);
            s.Copy(event);
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
extern const float kCreepyBioThresholdDanger;
extern const float kCreepyBioThresholdAggressive;

namespace NRadGame {

void CR14CreepyBioCS::FireEvents()
{
    for (unsigned short i = 0; i < components.numenabled; i++) {
        SR14CreepyBioCI &ci = components.entries[i];
        const SR14CreepyBioCD::SProperties &cd = (*datatable)[ci.dataidx];
        const C4Vector &dstate = states[cd.vtxcolor];
        ci.currentstate = 1;
        if (::NRadEngine::kCreepyBioThresholdDanger <= dstate.x) {
            ci.currentstate = ::NRadEngine::kCreepyBioThresholdAggressive <= dstate.y ? 3 : 2;
        }
        if (ci.currentstate != ci.prevstate) {
            switch (ci.currentstate) {
            case 1:
                if (ci.flags.True(8)) {
                    FireEvent(cd.eventinactivecutter);
                    ci.flags.SetTo(8, 0);
                }
                if (ci.prevstate == 2)
                    FireEvent(cd.eventinactive);
                if (ci.prevstate == 3)
                    FireEvent(cd.eventrelaxed);
                break;
            case 2:
                if (ci.prevstate == 1) {
                    if (ci.flags.True(4))
                        FireEvent(cd.eventactivecutter);
                    FireEvent(cd.eventactive);
                }
                if (ci.prevstate == 3)
                    FireEvent(cd.eventrelaxed);
                break;
            case 3:
                if (ci.prevstate == 2)
                    FireEvent(cd.eventaggressive);
                if (ci.prevstate == 1) {
                    if (ci.flags.True(4))
                        FireEvent(cd.eventactivecutter);
                    FireEvent(cd.eventactive);
                }
                break;
            }
        }
        ci.prevstate = ci.currentstate;
    }
}

}
}

namespace NRadEngine {
namespace NRadGame {
CR14CreepyBioCS::CR14CreepyBioCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , eventcbhandle((unsigned __int64)-1)
    , thresholddanger(0.0f)
    , thresholdaggressive(0.0f)
{
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14CreepyBioCS::~CR14CreepyBioCS()
{
}
}}
namespace NRadEngine {
namespace NRadGame {
int CR14CreepyBioCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14CreepyBioCS::InitCreepyBioCI, 0));
    eventbuffer.Setup(CMemParmsT<unsigned __int64>(64, 0));
    const unsigned int kMaxStates = 0x10000;
    unsigned int maxlength = 0;
    unsigned int badidx = 0;
    for (unsigned int compidx = 0; compidx < components.numitems; ++compidx) {
        const unsigned __int64 dataidx = components.entries[compidx].dataidx;
        const unsigned int stateidx = (*datatable)[dataidx].vtxcolor;
        badidx |= stateidx + 1 > kMaxStates;
        maxlength = CMath::Max(maxlength, CMath::Min(stateidx + 1, kMaxStates));
    }
    RAD_ASSERT(!badidx);
    states.Grow(0.0f, maxlength);
    creepstates.Initialize(gamespace->GetST()->Level()->Scene(), states);
    funcparams.Grow(0.0f, maxlength);
    for (unsigned int compidx = 0; compidx < components.numitems; ++compidx) {
        const unsigned __int64 dataidx = components.entries[compidx].dataidx;
        const unsigned int stateidx = (*datatable)[dataidx].vtxcolor;
        states[stateidx] = (*datatable)[dataidx].initialstate;
    }
    const unsigned __int64 dataidx = components.entries[0].dataidx;
    RAD_RETURN_ON_ERROR(activeampqtz.LoadAndInit((*datatable)[dataidx].qtzactiveamp, 0));
    RAD_RETURN_ON_ERROR(activehzqtz.LoadAndInit((*datatable)[dataidx].qtzactivehz, 0));
    RAD_RETURN_ON_ERROR(aggroampqtz.LoadAndInit((*datatable)[dataidx].qtzaggroamp, 0));
    RAD_RETURN_ON_ERROR(aggrohzqtz.LoadAndInit((*datatable)[dataidx].qtzaggrohz, 0));
    eventcbhandle = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14CreepyBioCS, &CR14CreepyBioCS::EventCB>(this, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14CreepyBioCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    playercshandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {
extern const float kCreepyBioThresholdDanger;
extern const float kCreepyBioThresholdAggressive;
namespace NRadGame {
void CR14CreepyBioCS::Update()
{
    cacheddt = GameSpaceClock()->TimeDelta();
    thresholddanger = kCreepyBioThresholdDanger;
    thresholdaggressive = kCreepyBioThresholdAggressive;
    for (unsigned __int64 i = eventbuffer.Used() - 1; i != (unsigned __int64)-1; --i) {
        SMeteredComponentEvent &event = eventbuffer.GetValue(i);
        const float timeout = event.timeout - cacheddt;
        event.timeout = timeout;
        if (!(timeout > 0.0f))
            eventbuffer.RemoveKeyAt(i);
    }
    CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    CTransfQS playertrans = playercs->FinalTransform(hplayernavpool);
    cachedplayerpos = playertrans.t;
    CTransfQ worldtolevel;
    GameSpaceMT()->ComputeWorldToLevel(worldtolevel);
    cachedplayerpos = cachedplayerpos * worldtolevel;
    FireEvents();
    TaskedUpdate(&CR14CreepyBioCS::UpdateMT, components.numenabled, 32, "CR14CreepyBioCS");
}
}
}

namespace NRadEngine {
extern const float kCreepyBioSpinupTimeS;
extern const float kCreepyBioSpindownTimeS;
extern const float kCreepyBioPlayerAggroStart;
extern const float kCreepyBioPlayerAggroEnd;
extern const float kCreepyBioAmpActive;
extern const float kCreepyBioFrequencyActive;
extern const float kCreepyBioAmpAggressive;
extern const float kCreepyBioFrequencyAggressive;
extern const float kCreepyBioAmplitudeBias;

namespace NRadGame {
void CR14CreepyBioCS::UpdateMT(unsigned int sidx, unsigned int eidx)
{
    for (unsigned int i = sidx; i < eidx; ++i) {
        SR14CreepyBioCI &ci = components.entries[i];
        const unsigned __int64 dataidx = ci.dataidx;
        C4Vector &activestate = states[(*datatable)[ci.dataidx].vtxcolor];
        C2Vector &params = funcparams[(*datatable)[ci.dataidx].vtxcolor];

        const float dist = CMath::Max((ci.sphere.c - cachedplayerpos).Mag() - ci.sphere.r, 0.0f);
        const float mindist = kCreepyBioPlayerAggroEnd;
        const float range = kCreepyBioPlayerAggroStart - mindist;
        if (ci.SpinUp()) {
            if (ci.activity == 1.0f) {
                activestate.x = CMath::Saturate(activestate.x + cacheddt / kCreepyBioSpinupTimeS);
                if (CMath::FuzzyCmpEQ(activestate.x, 1.0f, 4.76837158e-07f))
                    ci.SetSpinUp(0);
            } else if (ci.activity == 0.0f) {
                activestate.x = CMath::Saturate(activestate.x - cacheddt / kCreepyBioSpindownTimeS);
                if (CMath::FuzzyCmpEQ(activestate.x, 0.0f, 4.76837158e-07f))
                    ci.SetSpinUp(0);
            }
        }

        const float time = CGlobal<CGEngineUniforms<SGPerFrameUniforms> >::Instance()->Uniforms().k_time0_X;
        activestate.y = 1.0f - CMath::Saturate((dist - mindist) / range);

        float newhz = activehzqtz[activestate.x] * kCreepyBioFrequencyActive * (1.0f - activestate.y);
        newhz += aggrohzqtz[activestate.y] * kCreepyBioFrequencyAggressive * activestate.x;
        float amplitude = activeampqtz[activestate.x] * kCreepyBioAmpActive * (1.0f - activestate.y);
        amplitude += aggrohzqtz[activestate.y] * kCreepyBioAmpAggressive * activestate.x;

        if (params.x != newhz) {
            const float oldphase = fmodf(time * params.x + params.y, 6.28318548f);
            const float newphase = fmodf(time * newhz, 6.28318548f);
            params.y = oldphase - newphase;
            params.x = newhz;
        }

        activestate.w = activestate.z;
        activestate.z = (CMath::Sin(params.x * time + params.y + dataidx) + 1.0f) * kCreepyBioAmplitudeBias * amplitude;
        if (activestate.x < 0.1f)
            activestate.y = 0.0f;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14CreepyBioCS::UpdateRenderingGlobal()
{
    CTable<CR14CreepyBioCS *> systems(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(systems);
    for (unsigned __int64 i = 0, used = systems.Used(); i < used; ++i)
        systems[i]->UpdateCreepStates();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14CreepyBioCS::SetLastHit(const CComponentHandle<CR14CreepyBioCS> &hcreep)
{
    CncaGameSpace::MT *globalgs = CGlobal<CR14Game>::Instance()->GlobalGameSpaceMT();
    CMemParmsT<unsigned __int64> mparms(globalgs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<MT *> scs(mparms);
    globalgs->GlobalFindComponentSystemMT<CR14CreepyBioCS>(&scs);
    const MT *matchcs = hcreep.ComponentSystem<CR14CreepyBioCS>();
    for (unsigned __int64 i = 0, used = scs.Used(); i < used; ++i) {
        if (scs[i] == matchcs)
            scs[i]->SetLastHit(hcreep.Component());
        else
            scs[i]->SetLastHit(SCompactPoolHandle());
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14CreepyBioCS::Shutdown()
{
    const unsigned __int64 cbhandle = eventcbhandle;
    eventbuffer.RemoveAll();
    if (cbhandle != (unsigned __int64)-1) {
        gamespace->GetST()->EventDB().UnregisterListener<SComponentEvent>(cbhandle);
        eventcbhandle = (unsigned __int64)-1;
    }
    RAD_RETURN_ON_ERROR(aggrohzqtz.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(aggroampqtz.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(activehzqtz.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(activeampqtz.UnloadAndShutdown());
    components.Shutdown();
    creepstates.Shutdown();
    states.Reset();
    funcparams.Reset();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine { namespace NRadGame {
SR14DangerUtils::ER14BioDanger CR14CreepyBioCS::QueryCreepDanger(const SMeshHit &hit)
{
    if (hit.gamespace == kEmptySymbol)
        return SR14DangerUtils::eBDNoDanger;
    CncaGameSpace *globalgs = CGlobal<CR14Game>::Instance()->GlobalGameSpace();
    CncaGameSpace::MT *gs = globalgs ? globalgs->GameSpaceMT(hit.gamespace) : 0;
    if (gs) {
        const MT *cs = gs->FindComponentSystemMT<CR14CreepyBioCS>();
        const CGMaterialFX *matfx = gs->GetMaterialFX(hit.bvhuserdata);
        if (cs && matfx && matfx->AssetID() == RAD_SYM("mfx_hazard_base"))
            return cs->QueryCreepDanger(hit.phhitresult.colpt);
    }
    return SR14DangerUtils::eBDNoDanger;
}
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14CreepyBioCS> CR14CreepyBioCS::GetTarget(const SMeshHit &hit)
{
    CComponentHandle<CR14CreepyBioCS> result;
    if (hit.gamespace != kEmptySymbol) {
        CncaGameSpace::MT *gs = CGlobal<CR14Game>::Instance()->GlobalGameSpace()->GameSpaceMT(hit.gamespace);
        if (gs) {
            CR14CreepyBioCS::MT *cs = gs->FindComponentSystemMT<CR14CreepyBioCS>();
            if (cs)
                return cs->GetTarget(hit.phhitresult.colpt);
        }
    }
    return result;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14CreepyBioCS::Cut(SCompactPoolHandle h, unsigned int cut)
{
    const CSymbol64 cutactive = RAD_SYM("cut_active");
    const CSymbol64 cutinactive = RAD_SYM("cut_inactive");
    SR14CreepyBioCI &ci = components.Get(h);
    const SR14CreepyBioCD::SProperties &cd = (*datatable)[ci.dataidx];
    SMeteredComponentEvent event = cd.eventactivecutter;
    if (cut && !ci.CutterPower()) {
        event.name = cutactive;
        EventCB(event);
    } else if (!cut && ci.CutterPower()) {
        event.name = cutinactive;
        EventCB(event);
    }
}
}
}
