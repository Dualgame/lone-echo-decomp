#include "engine/libs/simulation/particles/csimulation.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/simulation/particles/cparticlesystem.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/threading/cspinlocker.h"

#include "simulation/particles/cparticlesystemcyclepool.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
CParticleCycle::CParticleCycle(unsigned int expand)
    : particles(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      parstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      tprev(0.0f) {
    particles.SetExpansion(expand);
    parstates.SetExpansion((unsigned __int64)expand * 2);
    age = 0.0f;
    sil = 0.0f;
    emitted = 0.0f;
    emitfrc = 0.0f;
    noactivity = 0;
    eframe = static_cast<unsigned int>(CEnvData<CSimulationData, 0>::Instance_().CurrentTick()) - 1;
    aspaceid = 0xffffffff;
    attrid = 0xffff;
    _pad = 0;
}
}

namespace NRadEngine {
CParticleCycle::~CParticleCycle() {}
}

namespace NRadEngine {
CParticleCycle *CParticleSystemCyclePool::Create(CParticleSystem *host, unsigned int pindex)
{
    CSpinLocker locker(lock, 0, 1);
    if (cycles.Allocated() == cycles.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, ">>>> WARNING: cycle pool %p is full (%llu entries).", this, cycles.Used()); } while (0);
        return 0;
    }
    CAllocatorSelect select(mspace);
    CParticleCycle *cycle = RAD_NEW(CParticleCycle)(pindex);
    cycles.Grow(cycle);
    cycle->host = host;
    cycle->pindex = static_cast<unsigned int>(cycles.Last());
    return cycle;
}
}

namespace NRadEngine {
void CParticleSystemCyclePool::Remove(CParticleCycle *cycle) {
    CSpinLocker lock_(lock, 0, 1);
    RAD_ASSERT(cycles.Used() > 0);
    const unsigned __int64 ci = cycle->pindex;
    const unsigned __int64 li = cycles.Last();
    RAD_ASSERT(cycle->pool == this);
    RAD_ASSERT(cycles[ci] == cycle);
    RAD_ASSERT(cycle->host != 0 && cycle->host->pscycl == cycle);
    cycle->host->EvaluateAttractable(1);
    cycle->host->pscycl = 0;
    cycle->host->opts.Clear(CParticleSystem::eInitialized);
    CAllocatorSelect s_(mspace);
    RAD_DELETE(cycle);
    if (ci != li) {
        CParticleCycle *lc = cycles[li];
        RAD_ASSERT(lc->pool == this);
        RAD_ASSERT(lc->pindex == li);
        cycles[ci] = lc;
        lc->pindex = static_cast<unsigned int>(ci);
    }
    cycles.RemoveLast();
}
}

namespace NRadEngine {
CParticleSystemCyclePool::CParticleSystemCyclePool(unsigned int n, CAllocator *a, const char *nm)
    : lock(),
      cycles(CMemParmsT<unsigned __int64>(n, 0, CMemoryContext::CurrentPtr())),
      mspace(a),
      cleani(0xffffffffu),
      opts(0),
      name(nm),
      _pad0(0) {}
}

namespace NRadEngine {
CParticleSystemCyclePool::~CParticleSystemCyclePool() {}
}
