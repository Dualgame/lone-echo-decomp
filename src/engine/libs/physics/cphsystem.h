#pragma once
#include "physics/cphid.h"

#include "engine/libs/events/ceventdb.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphzone.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CPhSystem; }
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine {
class CPhSystem {
public:
    ::NRadEngine::CAllocator * allocator;
    ::NRadEngine::CPhTable<::NRadEngine::CPhZone> zones;
    ::NRadEngine::C3Vector accels;
    ::NRadEngine::C3Vector forces;
    unsigned __int64 tmaxelapsedus;
    unsigned __int64 tfixedus;
    unsigned int tag;
    struct {
    public:
        unsigned int locked : 1;
        unsigned int unused : 31;
    } opts;
    ::NRadEngine::CEventDB events;
    unsigned __int64 ltotelapsed;
    unsigned __int64 ltotsims;
    unsigned __int64 lsimstepus;
    unsigned __int64 lelapsedus;
    unsigned __int64 ldynelapsedus;
    float lelapseds;
    float lelapseds_;
    float ldynelapseds;
    float ldynelapseds_;
protected:
    unsigned int IsLocked() const;
    void SetIsLocked(unsigned int);
    void SetElapsedEnvironment(unsigned __int64, unsigned __int64);
    void ZoneAdvanceSimulation(unsigned __int64, unsigned __int64);
public:
    static ::NRadEngine::CPhSystem & CurrentSystem();
    CPhSystem(::NRadEngine::CAllocator *);
    ~CPhSystem();
    void SimulationBefore();
    void SimulationAfter();
    void AdvanceSimulation(unsigned __int64);
    unsigned int AllocateUniqueTag();
    unsigned int NextUniqueTag() const;
    unsigned int EstimatedFPS() const;
    unsigned int EstimatedAverageFPS() const;
    unsigned int LastSimulationElapsed() const;
    unsigned int ElapsedUs() const;
    float Elapsed() const;
    float ElapsedInv() const;
    unsigned int DynElapsedUs() const;
    float DynElapsed() const;
    float DynElapsedInv() const;
    const ::NRadEngine::CEventDB & EventDB() const;
    ::NRadEngine::CEventDB & EventDB();
    ::NRadEngine::CAllocator * Allocator() const;
    unsigned __int64 MaxTimeStep() const;
    void SetMaxTimeStep(unsigned __int64);
    unsigned __int64 FixedTimeStep() const;
    void SetFixedTimeStep(unsigned __int64);
    const ::NRadEngine::C3Vector & NetAcceleration() const;
    const ::NRadEngine::C3Vector & NetForce() const;
    void SetNetAcceleration(const ::NRadEngine::C3Vector &);
    void AddToNetAcceleration(const ::NRadEngine::C3Vector &);
    void SetNetForce(const ::NRadEngine::C3Vector &);
    void AddToNetForce(const ::NRadEngine::C3Vector &);
    ::NRadEngine::CPhId CreateZone();
    void DeleteZone(::NRadEngine::CPhId);
    unsigned __int64 LiveZones() const;
    unsigned __int64 DeadZones() const;
    const ::NRadEngine::CPhZone & Zone(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhZone & Zone(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhZone> & Zones() const;
    ::NRadEngine::CPhTable<::NRadEngine::CPhZone> & Zones();
};
}
static_assert(sizeof(::NRadEngine::CPhSystem) == 240, "sizeof NRadEngine::CPhSystem");
static_assert(offsetof(::NRadEngine::CPhSystem, allocator) == 0, "offsetof NRadEngine::CPhSystem::allocator");
static_assert(offsetof(::NRadEngine::CPhSystem, zones) == 8, "offsetof NRadEngine::CPhSystem::zones");
static_assert(offsetof(::NRadEngine::CPhSystem, accels) == 72, "offsetof NRadEngine::CPhSystem::accels");
static_assert(offsetof(::NRadEngine::CPhSystem, forces) == 84, "offsetof NRadEngine::CPhSystem::forces");
static_assert(offsetof(::NRadEngine::CPhSystem, tmaxelapsedus) == 96, "offsetof NRadEngine::CPhSystem::tmaxelapsedus");
static_assert(offsetof(::NRadEngine::CPhSystem, tfixedus) == 104, "offsetof NRadEngine::CPhSystem::tfixedus");
static_assert(offsetof(::NRadEngine::CPhSystem, tag) == 112, "offsetof NRadEngine::CPhSystem::tag");
static_assert(offsetof(::NRadEngine::CPhSystem, opts) == 116, "offsetof NRadEngine::CPhSystem::opts");
static_assert(offsetof(::NRadEngine::CPhSystem, events) == 120, "offsetof NRadEngine::CPhSystem::events");
static_assert(offsetof(::NRadEngine::CPhSystem, ltotelapsed) == 184, "offsetof NRadEngine::CPhSystem::ltotelapsed");
static_assert(offsetof(::NRadEngine::CPhSystem, ltotsims) == 192, "offsetof NRadEngine::CPhSystem::ltotsims");
static_assert(offsetof(::NRadEngine::CPhSystem, lsimstepus) == 200, "offsetof NRadEngine::CPhSystem::lsimstepus");
static_assert(offsetof(::NRadEngine::CPhSystem, lelapsedus) == 208, "offsetof NRadEngine::CPhSystem::lelapsedus");
static_assert(offsetof(::NRadEngine::CPhSystem, ldynelapsedus) == 216, "offsetof NRadEngine::CPhSystem::ldynelapsedus");
static_assert(offsetof(::NRadEngine::CPhSystem, lelapseds) == 224, "offsetof NRadEngine::CPhSystem::lelapseds");
static_assert(offsetof(::NRadEngine::CPhSystem, lelapseds_) == 228, "offsetof NRadEngine::CPhSystem::lelapseds_");
static_assert(offsetof(::NRadEngine::CPhSystem, ldynelapseds) == 232, "offsetof NRadEngine::CPhSystem::ldynelapseds");
static_assert(offsetof(::NRadEngine::CPhSystem, ldynelapseds_) == 236, "offsetof NRadEngine::CPhSystem::ldynelapseds_");
namespace NRadEngine {
class CPhSystemSelect {
public:
    ::NRadEngine::CPhSystem * previous;
    CPhSystemSelect(::NRadEngine::CPhSystem *);
    ~CPhSystemSelect();
};
}
static_assert(sizeof(::NRadEngine::CPhSystemSelect) == 8, "sizeof NRadEngine::CPhSystemSelect");
static_assert(offsetof(::NRadEngine::CPhSystemSelect, previous) == 0, "offsetof NRadEngine::CPhSystemSelect::previous");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {

inline CPhZone &CPhSystem::Zone(CPhId z) { RAD_ASSERT(z.id != 0); RAD_ASSERT(zones[z.id].Alive()); return zones[z.id]; }
inline const CPhTable<CPhZone> &CPhSystem::Zones() const { return zones; }
inline CPhTable<CPhZone> &CPhSystem::Zones() { return zones; }

}
namespace NRadEngine {
inline unsigned int CPhSystem::ElapsedUs() const { return (unsigned int)lelapsedus; }
inline float CPhSystem::Elapsed() const { return lelapseds; }
inline float CPhSystem::ElapsedInv() const { return lelapseds_; }
inline unsigned int CPhSystem::DynElapsedUs() const { return (unsigned int)ldynelapsedus; }
inline float CPhSystem::DynElapsed() const { return ldynelapseds; }
inline float CPhSystem::DynElapsedInv() const { return ldynelapseds_; }
}

namespace NRadEngine {
inline CPhSystem &CPhSystem::CurrentSystem() { return *CGlobal<CPhSystem>::Instance(); }
inline unsigned int CPhSystem::AllocateUniqueTag() { RAD_ASSERT(tag != 0xFFFFFFFF); return ++tag; }
inline unsigned __int64 CPhSystem::FixedTimeStep() const { return tfixedus; }
inline void CPhSystem::SetFixedTimeStep(unsigned __int64 stepus) { tfixedus = stepus; }
inline void CPhSystem::SetNetAcceleration(const C3Vector &accel) { accels = accel; }
}

namespace NRadEngine { inline CEventDB &CPhSystem::EventDB() { return events; } }
namespace NRadEngine {
inline const C3Vector &CPhSystem::NetAcceleration() const { return accels; }
inline const C3Vector &CPhSystem::NetForce() const { return forces; }
}
namespace NRadEngine { inline void CPhSystem::SetMaxTimeStep(unsigned __int64 us) { RAD_ASSERT(n > 0); tmaxelapsedus = us; } }

#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
inline unsigned int CPhSystem::IsLocked() const { return opts.locked; }
inline void CPhSystem::SetIsLocked(unsigned int on) { opts.locked = on; }
inline CPhSystemSelect::CPhSystemSelect(CPhSystem *system) {
    CGlobal<CPhSystem> physys(0);
    previous = physys.Instance();
    physys.SelectInstance(system);
}
inline CPhSystemSelect::~CPhSystemSelect() {
    CGlobal<CPhSystem> physys(0);
    physys.SelectInstance(previous);
}
}
