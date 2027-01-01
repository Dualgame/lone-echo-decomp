#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/profile/ctimer.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
CGlobal<CPhSystem, 0> phsystem;
}

namespace NRadEngine {
void CPhSystem::SetElapsedEnvironment(unsigned __int64 elapsed, unsigned __int64 dynelapsed) {
    RAD_ASSERT(elapsed > 0);
    if (elapsed > tmaxelapsedus)
        elapsed = tmaxelapsedus;
    if (dynelapsed > tmaxelapsedus)
        dynelapsed = tmaxelapsedus;
    lelapsedus = elapsed;
    lelapseds = lelapsedus * 1e-6f;
    lelapseds_ = 1.0f / lelapseds;
    ldynelapsedus = dynelapsed;
    ldynelapseds = ldynelapsedus * 1e-6f;
    ldynelapseds_ = 1.0f / ldynelapseds;
}

void CPhSystem::ZoneAdvanceSimulation(unsigned __int64 i, unsigned __int64 elapsed) {
    CPhZone &zone = zones[i];
    if (!zone.Active() || !zone.Advances())
        return;
    const unsigned __int64 dynelapsed = elapsed;
    if (zone.tfixedus > 0) {
        if (elapsed < zone.tfixedus)
            elapsed = zone.tfixedus;
    } else if (tfixedus && elapsed < tfixedus) {
        elapsed = tfixedus;
    }
    SetElapsedEnvironment(elapsed, dynelapsed);
    zone.AdvanceSimulation();
    zone.ProcessEvents();
}
}

namespace NRadEngine {
CPhSystem::CPhSystem(CAllocator *allocator_)
    : allocator(allocator_),
      zones(CMemParmsT<unsigned __int64>(5, 0, CMemoryContext::CurrentPtr())),
      accels(0.0f),
      forces(0.0f),
      tmaxelapsedus(10000000),
      tfixedus(0),
      tag(0),
      events(CMemParmsT<unsigned __int64>(16, 0, CMemoryContext::CurrentPtr())),
      ltotelapsed(0),
      ltotsims(0),
      lsimstepus(0),
      lelapsedus(0),
      lelapseds(0.0f),
      lelapseds_(0.0f) {
    RAD_ASSERT(allocator != 0);
    opts.locked = 0;
    zones.Grow();
    RAD_ASSERT(zones.Used() == 1);
}
}

namespace NRadEngine {
CPhSystem::~CPhSystem() {
    CPhSystemSelect s_(this);
    RAD_ASSERT(zones.Used() >= 1);
    for (unsigned __int64 i = 1; i < zones.Used(); ++i) {
        if (zones[i].Alive())
            zones[i].Destruct_();
    }
    zones.Reset();
}
}
void NRadEngine::CPhSystem::SimulationBefore() {}

void NRadEngine::CPhSystem::SimulationAfter() {}

namespace NRadEngine {
void CPhSystem::AdvanceSimulation(unsigned __int64 elapsed) {
    if (elapsed == 0)
        return;
    CProfileTimer timer;
    CPhSystemSelect s_(this);
    timer.Save();
    SetIsLocked(1);
    for (unsigned __int64 i = 1, used = zones.Used(); i < used; ++i)
        ZoneAdvanceSimulation(i, elapsed);
    SetIsLocked(0);
    forces = C3Vector(0.0f);
    if (ltotelapsed > 3000000) {
        ltotsims = 0;
        ltotelapsed = 0;
    }
    lsimstepus = timer.DeltaAsMicroSeconds();
    ltotelapsed += lsimstepus;
    ++ltotsims;
    events.FireDeferred();
}
}

namespace NRadEngine {
CPhId CPhSystem::CreateZone() {
    RAD_ASSERT(IsLocked() == false);
    CPhSystemSelect s_(this);
    CAllocatorSelect select_(allocator);
    CPhZone &item = zones.AddItem(CPhId(0xffffffff), AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhSystem::DeleteZone(CPhId id) {
    RAD_ASSERT(IsLocked() == false);
    RAD_ASSERT(id != 0);
    CPhSystemSelect s_(this);
    CAllocatorSelect select_(allocator);
    zones.RemoveItem(id);
}
}
