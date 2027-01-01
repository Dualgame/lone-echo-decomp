#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/threading/cspinlock.h"
#include <stddef.h>
namespace NRadEngine { class CParticle; }
namespace NRadEngine { class CParticleState; }
namespace NRadEngine { class CParticleSystem; }
namespace NRadEngine { class CParticleCycle; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CParticleSystemCyclePool; }
namespace NRadEngine {
class CParticleCycle {
public:
    ::NRadEngine::CTable<::NRadEngine::CParticle> particles;
    ::NRadEngine::CTable<::NRadEngine::CParticleState> parstates;
    float age;
    float sil;
    float emitted;
    float emitfrc;
    ::NRadEngine::C3Vector tprev;
    ::NRadEngine::C33Matrix rprev;
    float funcof[44];
    unsigned int eframe;
    unsigned int noactivity;
    ::NRadEngine::CLinkedList<::NRadEngine::CParticleSystem> spawns;
    unsigned int aspaceid;
    unsigned short attrid;
    unsigned short unused;
    ::NRadEngine::CBox bounds;
    unsigned int pindex;
    unsigned int _pad;
    ::NRadEngine::CParticleSystem * host;
protected:
    CParticleCycle(unsigned int);
    ~CParticleCycle();
public:
    const ::NRadEngine::CTable<::NRadEngine::CParticleState> & ParticleStates() const;
    const ::NRadEngine::CTable<::NRadEngine::CParticle> & Particles() const;
    friend class CParticleSystemCyclePool;
    friend class CMemory;
};
}
static_assert(sizeof(::NRadEngine::CParticleCycle) == 432, "sizeof NRadEngine::CParticleCycle");
static_assert(offsetof(::NRadEngine::CParticleCycle, particles) == 0, "offsetof NRadEngine::CParticleCycle::particles");
static_assert(offsetof(::NRadEngine::CParticleCycle, parstates) == 56, "offsetof NRadEngine::CParticleCycle::parstates");
static_assert(offsetof(::NRadEngine::CParticleCycle, age) == 112, "offsetof NRadEngine::CParticleCycle::age");
static_assert(offsetof(::NRadEngine::CParticleCycle, sil) == 116, "offsetof NRadEngine::CParticleCycle::sil");
static_assert(offsetof(::NRadEngine::CParticleCycle, emitted) == 120, "offsetof NRadEngine::CParticleCycle::emitted");
static_assert(offsetof(::NRadEngine::CParticleCycle, emitfrc) == 124, "offsetof NRadEngine::CParticleCycle::emitfrc");
static_assert(offsetof(::NRadEngine::CParticleCycle, tprev) == 128, "offsetof NRadEngine::CParticleCycle::tprev");
static_assert(offsetof(::NRadEngine::CParticleCycle, rprev) == 140, "offsetof NRadEngine::CParticleCycle::rprev");
static_assert(offsetof(::NRadEngine::CParticleCycle, funcof) == 176, "offsetof NRadEngine::CParticleCycle::funcof");
static_assert(offsetof(::NRadEngine::CParticleCycle, eframe) == 352, "offsetof NRadEngine::CParticleCycle::eframe");
static_assert(offsetof(::NRadEngine::CParticleCycle, noactivity) == 356, "offsetof NRadEngine::CParticleCycle::noactivity");
static_assert(offsetof(::NRadEngine::CParticleCycle, spawns) == 360, "offsetof NRadEngine::CParticleCycle::spawns");
static_assert(offsetof(::NRadEngine::CParticleCycle, aspaceid) == 384, "offsetof NRadEngine::CParticleCycle::aspaceid");
static_assert(offsetof(::NRadEngine::CParticleCycle, attrid) == 388, "offsetof NRadEngine::CParticleCycle::attrid");
static_assert(offsetof(::NRadEngine::CParticleCycle, unused) == 390, "offsetof NRadEngine::CParticleCycle::unused");
static_assert(offsetof(::NRadEngine::CParticleCycle, bounds) == 392, "offsetof NRadEngine::CParticleCycle::bounds");
static_assert(offsetof(::NRadEngine::CParticleCycle, pindex) == 416, "offsetof NRadEngine::CParticleCycle::pindex");
static_assert(offsetof(::NRadEngine::CParticleCycle, _pad) == 420, "offsetof NRadEngine::CParticleCycle::_pad");
static_assert(offsetof(::NRadEngine::CParticleCycle, host) == 424, "offsetof NRadEngine::CParticleCycle::host");
namespace NRadEngine {
class CParticleSystemCyclePool {
public:
    ::NRadEngine::CSpinLock lock;
    ::NRadEngine::CTable<::NRadEngine::CParticleCycle *> cycles;
    ::NRadEngine::CAllocator * mspace;
    unsigned int cleani;
    ::NRadEngine::CFlagsT<unsigned int,1> opts;
    const char * name;
    ::NRadEngine::SPad<48> _pad0;
protected:
    ::NRadEngine::CParticleCycle * Create(::NRadEngine::CParticleSystem *, unsigned int);
    void Remove(::NRadEngine::CParticleCycle *);
public:
    CParticleSystemCyclePool(unsigned int, ::NRadEngine::CAllocator *, const char *);
    ~CParticleSystemCyclePool();
    unsigned int Allocated() const;
    unsigned int Used() const;
    unsigned int DisableCleanup() const;
    ::NRadEngine::CAllocator * Allocator() const;
    void SetDisableCleanup(unsigned int);
    void Heartbeat();
    friend class CParticleSystem;
};
}
static_assert(sizeof(::NRadEngine::CParticleSystemCyclePool) == 192, "sizeof NRadEngine::CParticleSystemCyclePool");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, lock) == 0, "offsetof NRadEngine::CParticleSystemCyclePool::lock");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, cycles) == 64, "offsetof NRadEngine::CParticleSystemCyclePool::cycles");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, mspace) == 120, "offsetof NRadEngine::CParticleSystemCyclePool::mspace");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, cleani) == 128, "offsetof NRadEngine::CParticleSystemCyclePool::cleani");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, opts) == 132, "offsetof NRadEngine::CParticleSystemCyclePool::opts");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, name) == 136, "offsetof NRadEngine::CParticleSystemCyclePool::name");
static_assert(offsetof(::NRadEngine::CParticleSystemCyclePool, _pad0) == 144, "offsetof NRadEngine::CParticleSystemCyclePool::_pad0");
namespace NRadEngine {
class CCyclePoolSelect {
public:
    ::NRadEngine::CParticleSystemCyclePool * prev_;
    CCyclePoolSelect(::NRadEngine::CParticleSystemCyclePool *);
    ~CCyclePoolSelect();
};
}
static_assert(sizeof(::NRadEngine::CCyclePoolSelect) == 8, "sizeof NRadEngine::CCyclePoolSelect");
static_assert(offsetof(::NRadEngine::CCyclePoolSelect, prev_) == 0, "offsetof NRadEngine::CCyclePoolSelect::prev_");
#include "engine/libs/simulation/particles/csimulation.h"
#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine {
inline CAllocator *CParticleSystemCyclePool::Allocator() const { return mspace; }
inline CCyclePoolSelect::CCyclePoolSelect(CParticleSystemCyclePool *pool) {
    CSimulationData &current = CEnvData<CSimulationData, 0>::Instance_();
    prev_ = current.CyclePool();
    current.SetCyclePool(pool);
}
}

inline const ::NRadEngine::CTable<::NRadEngine::CParticleState> & NRadEngine::CParticleCycle::ParticleStates() const { return parstates; }

#include "simulation/particles/cparticle.h"
#include "simulation/particles/cparticlestate.h"
namespace NRadEngine {
inline CCyclePoolSelect::~CCyclePoolSelect() {
    CSimulationData *current = CEnvData<CSimulationData, 0>::Instance();
    current->SetCyclePool(prev_);
}
}
