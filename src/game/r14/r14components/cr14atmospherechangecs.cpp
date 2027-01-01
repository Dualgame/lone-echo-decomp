#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "components/ccomponentsystem.h"
#include "events/ceventdb.h"
#include "physics/cphsystem.h"
#include "physics/cphid.h"
#include "physics/cphzone.h"
#include "events/cevent.h"
#include "nodes/clevel.h"

namespace NRadEngine { extern template void CCompactPool<NRadGame::SR14AtmosphereChangeCI, SComponentID>::Shutdown(); }
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/essentials/safecast.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "components/cphysicscs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cpheventbase.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
namespace NRadGame {
int SR14AtmosphereChangeCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(inatmosphere);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14AtmosphereChangeCS::OnComponentDisabled(SCompactPoolHandle h)
{
    components.Get(h).phtarget.ResolveRegionEvent()->SetLocallyActive(0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14AtmosphereChangeCS::OnComponentEnabled(SCompactPoolHandle h)
{
    components.Get(h).phtarget.ResolveRegionEvent()->SetLocallyActive(1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14AtmosphereChangeCS::InitAtmosphereChangeCI(SR14AtmosphereChangeCI &ci, const SR14AtmosphereChangeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.inatmosphere = cd.startinatmosphere;
    ci.targets.Setup(CMemParmsT<unsigned __int64>(32, 0, mspace), 0);
    CLevel *level = gamespace->GetST()->Level();
    const CPhTarget &zonetarget = level->Zone();
    CPhZone *z = zonetarget.ResolveZone();
    RAD_ASSERT(z != nullptr);
    CAllocatorSelect s_(z->Allocator());
    CPhId evtid = z->CreateRegionEvent();
    CPhRegionEvent &phevt = z->RegionEvent(evtid);
    ci.phtarget = phevt.Target();
    phevt.SetContext(this);
    phevt.SetEventData(comphandle.AsUint32());
    for (unsigned __int64 i = 0; i < cd.actorvolumes.Used(); ++i)
        phevt.AddBox(cd.actorvolumes[i], 0);
    CTransfQ toworld = CNode3D::ComputeLocalToWorldTransfQ(gamespace->GetST()->Level());
    phevt.SetPosition(toworld.T(), 0);
    phevt.SetOrientation(toworld.R(), 1);
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    CSymbol64 evtfilter = SPhRegionEventRecord::MakeFilter(phevt);
    ci.phcallback = eventdb.RegisterListener<SPhRegionEventRecord>(evtfilter, CCallback<const SPhRegionEventRecord &, unsigned int>::Create<&CR14AtmosphereChangeCS::PhysEventCB>());
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14AtmosphereChangeCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14AtmosphereChangeCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14AtmosphereChangeCS::PhysEventCB(const SPhRegionEventRecord &record)
{
    CPhRegionEvent *evt = record.region.ResolveRegionEvent();
    if (evt) {
        CR14AtmosphereChangeCS *cs = static_cast<CR14AtmosphereChangeCS *>(evt->Context());
        SR14AtmosphereChangeCI &ci = cs->components.Get(SCompactPoolHandle(evt->EventData()));
        if (record.type == SPhRegionEventRecord::eEnter) {
            ci.targets.Grow(record.body);
        } else if (record.type == SPhRegionEventRecord::eExit) {
            for (unsigned __int64 i = 0; i < ci.targets.Used(); ++i) {
                if (ci.targets[i] == record.body) {
                    ci.targets.SwapEntries(i, ci.targets.Last());
                    ci.targets.RemoveLast();
                    break;
                }
            }
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14AtmosphereChangeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14AtmosphereChangeCS::InitAtmosphereChangeCI, 0));
    return 0;
}
}}

namespace NRadEngine {
int NRadEngine::NRadGame::CR14AtmosphereChangeCS::Shutdown()
{
    CEventDB &events = CGlobal<CPhSystem>(0)->EventDB();
    CLevel *level = gamespace->GetST()->Level();
    CPhZone *pz = level->Zone().ResolveZone();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14AtmosphereChangeCI &ci = components.entries[i];
        if (ci.phcallback != (unsigned __int64)-1) {
            events.UnregisterListener<SPhRegionEventRecord>(ci.phcallback);
            ci.phcallback = (unsigned __int64)-1;
        }
        pz->DeleteRegionEvent(ci.phtarget.Id());
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14AtmosphereChangeCS::SetInAtmosphere(SCompactPoolHandle h, unsigned int f)
{
    SR14AtmosphereChangeCI &ci = components.Get(h);
    if (ci.inatmosphere == f)
        return;
    ci.inatmosphere = f;
    for (unsigned __int64 i = 0; i < ci.targets.Used(); ++i) {
        CPhBody *b = ci.targets[i].ResolveBody();
        if (b && b->Context() && b->Context()->IsType<CPhysicsCS::MT>()) {
            CPhysicsCS::MT *pcs = static_cast<CPhysicsCS::MT *>(b->Context());
            SActor actor = pcs->ComponentOwner(SCompactPoolHandle(uint32_(b->IntContext())));
            CLocalComponentHandle<CR14InAtmosphereCS> ia(pcs->GameSpaceMT(), actor, kEmptySymbol);
            if (ia.Valid())
                ia.ComponentSystem<CR14InAtmosphereCS>()->DeferredSetInAtmosphere(ia.Component(), f);
        }
    }
}
}
}
