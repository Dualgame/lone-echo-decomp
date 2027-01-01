#include "components/ceventcs.h"
#include "containers/ccompactpool.h"
#include "events/cevent.h"
#include "nodes/ccameranode.h"
#include "physics/cphregionevent.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "physics/cphsystem.h"
#include "physics/cphzone.h"
#include "nodes/clevel.h"
#include "nodes/ceventnode.h"
#include "essentials/cmemorycontext.h"
#include "events/ceventdb.h"
#include "events/ceventdb_impl.h"
#include <stddef.h>
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/cphsystem.h"
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitCI) == 8, "sizeof NRadEngine::SInitCI");
static_assert(offsetof(::NRadEngine::SInitCI, tcs) == 0, "offsetof NRadEngine::SInitCI::tcs");

#include "engine/libs/components/ceventcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/physics/cphbody.h"
namespace NRadEngine {
int SEventCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    return 0;
}
}

namespace NRadEngine {
int CEventCS::InitEventCI(SEventCI &ci, const SEventCD::SResource &eventcd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitCI &init = *static_cast<SInitCI *>(context);
    const SEventCD::SProperties &cd = eventcd.eventdatatable[dataidx];
    ci.dataidx = dataidx;
    ci.transformcshandle.Set(init.tcs->GetMT(), init.tcs->Component(compid.actor, kEmptySymbol));
    ci.node = nullptr;
    if (cd.FollowActorTransform()) {
        ci.node = RAD_NEW_IN_(*mspace, CEventNode)();
        init.tcs->Attach(ci.transformcshandle.Component(), ci.node);
    }
    CLevel *level = gamespace->GetST()->Level();
    CPhZone *z = level->Zone().ResolveZone();
    RAD_ASSERT(z != nullptr);
    CAllocatorSelect s_(z->Allocator());
    CPhId evtid = z->CreateRegionEvent();
    CPhRegionEvent &phevt = z->RegionEvent(evtid);
    ci.phtarget = phevt.Target();
    phevt.SetContext(this);
    phevt.SetEventData(comphandle.AsUint32());
    phevt.BodyMask() = 0x80000000;
    if (cd.CameraCollision())
        phevt.BodyMask().Set(0x20000000);
    if (cd.PlayerCollision())
        phevt.BodyMask().Set(0x10000000);
    if (cd.AnyCollision())
        phevt.BodyMask() = 0;
    for (unsigned __int64 j = 0, jused = cd.boxes.Used(); j < jused; ++j)
        phevt.AddBox(cd.boxes[j], 0);
    for (unsigned __int64 j = 0, jused = cd.spheres.Used(); j < jused; ++j)
        phevt.AddSphere(cd.spheres[j], 0);
    CTransfQ leveltoworld = CNode3D::ComputeLocalToWorldTransfQ(gamespace->GetST()->Level());
    phevt.SetPosition(leveltoworld.T(), 0);
    phevt.SetOrientation(leveltoworld.R(), 1);
    if (cd.FollowActorTransform()) {
        RAD_ASSERT(ci.node != nullptr);
        ci.node->SetEvent(ci.phtarget);
        CTransfQ evtxform = init.tcs->ComputeLocalToWorldTransfQ(ci.transformcshandle.Component());
        phevt.SetOrientation(evtxform.R(), 0);
        phevt.SetPosition(evtxform.T(), 0);
        phevt.ItemZone().MTLock();
        phevt.UpdateBounds();
        phevt.ItemZone().MTUnlock();
    }
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    CSymbol64 evtfilter = SPhRegionEventRecord::MakeFilter(phevt);
    ci.phcallback = eventdb.RegisterListener<SPhRegionEventRecord>(evtfilter, CCallback<const SPhRegionEventRecord &, unsigned int>::Create<&CEventCS::PhysEventCB>());
    ci.phtarget.ResolveItem()->SetLocallyActive(0);
    return 0;
}
}

namespace NRadEngine {
int CEventCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CEventCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
void CEventCS::OnComponentEnabled(SCompactPoolHandle h)
{
    auto& target = components.Get(h).phtarget;
    if (!target.ResolveItem()->LocallyActive())
        target.ResolveItem()->SetLocallyActive(1);
}
}

namespace NRadEngine {
void CEventCS::OnComponentDisabled(SCompactPoolHandle h)
{
    auto& target = components.Get(h).phtarget;
    if (target.ResolveItem()->LocallyActive()) {
        target.ResolveRegionEvent()->ForceExitEvents();
        target.ResolveItem()->SetLocallyActive(0);
    }
}
}

namespace NRadEngine {
unsigned int CEventCS::PhysicsInside(SCompactPoolHandle hcomp, CComponentHandle<CPhysicsCS> &physics)
{
    CPhRegionEvent *evt = components.Get(hcomp).phtarget.ResolveRegionEvent();
    if (evt && evt->CPhItem::Active() && physics.Valid()) {
        const CTable<CPhTarget> *bodies = physics.ComponentSystem<CPhysicsCS>()->Bodies(physics.Component());
        for (unsigned __int64 bidx = 0, bused = bodies->Used(); bidx < bused; ++bidx) {
            CPhTarget bodytgt = (*bodies)[bidx];
            CPhBody *body = bodytgt.ResolveBody();
            if (body && CGeoMath::Interferes(body->BodyType(), evt->EventType(), body->EventMask(), evt->BodyMask()) && evt->BodyInterferes(*body))
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CEventCS::PhysEventCB(const SPhRegionEventRecord &record)
{
    CPhRegionEvent *event = record.region.ResolveRegionEvent();
    if (event) {
        CEventCS *compsys = static_cast<CEventCS *>(event->Context());
        SCompactPoolHandle handle(event->EventData());
        if (record.type == SPhRegionEventRecord::eEnter)
            compsys->OnEnter(handle, record);
        else if (record.type == SPhRegionEventRecord::eExit)
            compsys->OnExit(handle, record);
    }
    return 0;
}
}

namespace NRadEngine {
CEventCS::CEventCS(const CComponentSystemInit &init) : CComponentSystem(init), data(nullptr) {}
}

namespace NRadEngine {
CEventCS::~CEventCS() {}
}

namespace NRadEngine {
int CEventCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    CTransformCS *tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ceventcs.cpp", 247,
                                          RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in gamespace (%s) during CEventCS::Initialize", "");

    SInitCI init;
    init.tcs = tcs;
    return InitializeComponentsFromData(data, components, &CEventCS::InitEventCI, &init);
}
}

namespace NRadEngine {
int CEventCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SEventCI &ci = components.entries[i];
        if (ci.phcallback != 0xffffffffffffffff) {
            CEventDB &events = CGlobal<CPhSystem>::Instance()->EventDB();
            events.UnregisterListener<SPhRegionEventRecord>(ci.phcallback);
            ci.phcallback = 0xffffffffffffffff;
        }
        CLevel *level = gamespace->GetST()->Level();
        CPhZone *pz = level->Zone().ResolveZone();
        pz->DeleteRegionEvent(ci.phtarget.Id());
        if (ci.node) {
            RAD_DELETE_IN_(*mspace, ci.node);
            ci.node = nullptr;
        }
    }
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CEventCS::OnEnter(SCompactPoolHandle handle, const SPhRegionEventRecord &record)
{
    EmitOnEnter(handle);
    const SEventCD::SProperties &cd = data->eventdatatable[components.Get(handle).dataidx];
    if (cd.enterevent == kEmptySymbol)
        return;
    if (cd.flags.True(0x10))
        gamespace->SendComponentEventGlobal(cd.enterevent, ComponentOwner(handle), cd.lookup.name);
    else
        gamespace->SendComponentEvent(cd.enterevent, ComponentOwner(handle), cd.lookup.name);
}
}

namespace NRadEngine {
void CEventCS::OnExit(SCompactPoolHandle handle, const SPhRegionEventRecord & record)
{
    EmitOnExit(handle);
    const SEventCI & ci = components.Get(handle);
    const SEventCD::SProperties & cd = data->eventdatatable[ci.dataidx];
    if (cd.exitevent != kEmptySymbol)
    {
        if (cd.flags.True(0x20))
            gamespace->SendComponentEventGlobal(cd.exitevent, ComponentOwner(handle), cd.lookup.name);
        else
            gamespace->SendComponentEvent(cd.exitevent, ComponentOwner(handle), cd.lookup.name);
    }
}
}
