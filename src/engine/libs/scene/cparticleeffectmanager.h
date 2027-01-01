#pragma once

#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGPUParticleSystemNode; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CParticleEffectNodeHandle; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
class CParticleEffectManager {
public:
    enum EPoolFullAction : int { eDefault = 0, eEvictOld = 1, eAllocNew = 2 };
    struct SPoolData {
    public:
        ::NRadEngine::CSymbol64 id;
        ::NRadEngine::CParticleEffectManager::EPoolFullAction poolfull;
        unsigned int initialcount;
        unsigned int maxcount;
        ::NRadEngine::SPad<4> _pad0;
    };
    struct SPool {
    public:
        ::NRadEngine::CSymbol64 id;
        ::NRadEngine::CParticleEffectManager::EPoolFullAction poolfull;
        ::NRadEngine::SPad<4> _pad0;
        ::NRadEngine::CSimpleTable<::NRadEngine::CGPUParticleSystemNode *> pool;
        SPool();
    };
    unsigned __int64 nextid;
    ::NRadEngine::CSpinLockPtr createlock;
    ::NRadEngine::CAllocator * alloc;
    ::NRadEngine::CSimpleTable<::NRadEngine::CParticleEffectManager::SPool> pools;
    ::NRadEngine::CTable<::NRadEngine::CGPUParticleSystemNode *> activefx;
    ::NRadEngine::CTable<::NRadEngine::CGPUParticleSystemNode *> deathlist;
    ::NRadEngine::CTable<::NRadEngine::CPair<::NRadEngine::CGPUParticleSystemNode *,::NRadEngine::CNode3D *> > attachlist;
    unsigned int logdelay;
    ::NRadEngine::SPad<4> _pad0;
private:
    ::NRadEngine::CParticleEffectManager::SPool * FindPool(::NRadEngine::CSymbol64);
    void AddToPool(::NRadEngine::CParticleEffectManager::SPool &, ::NRadEngine::CGPUParticleSystemNode *);
    unsigned int IsInPool(::NRadEngine::CParticleEffectManager::SPool &, const ::NRadEngine::CGPUParticleSystemNode *);
    ::NRadEngine::CGPUParticleSystemNode * GrowPool(::NRadEngine::CParticleEffectManager::SPool &);
    ::NRadEngine::CGPUParticleSystemNode * PoolAlloc(::NRadEngine::CParticleEffectManager::SPool &);
    ::NRadEngine::CGPUParticleSystemNode * Alloc(::NRadEngine::CSymbol64);
    void Free(::NRadEngine::CGPUParticleSystemNode *);
    void ProcessDeathListInternal();
public:
    CParticleEffectManager() : nextid(0), alloc(nullptr), logdelay(0) {}
    ~CParticleEffectManager()
    {
        if (Initialized())
            Shutdown();
    }
    void Initialize(::NRadEngine::CAllocator *);
    void Shutdown();
    void Update();
    void ProcessDeathList();
    void SetupPools(unsigned int, const ::NRadEngine::CParticleEffectManager::SPoolData *);
    void ResetPools();
    const ::NRadEngine::CParticleEffectNodeHandle CreateEffect(::NRadEngine::CSymbol64, const ::NRadEngine::CTransfQS &, ::NRadEngine::CNode3D *, unsigned int);
    unsigned int DestroyEffect(const ::NRadEngine::CParticleEffectNodeHandle &);
    unsigned int DestroyEffect(::NRadEngine::CParticleEffectNodeHandle &);
    unsigned int Initialized() const;
    const ::NRadEngine::CTable<::NRadEngine::CGPUParticleSystemNode *> & ActiveFX() const;
};
}
static_assert(sizeof(::NRadEngine::CParticleEffectManager) == 240, "sizeof NRadEngine::CParticleEffectManager");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, nextid) == 0, "offsetof NRadEngine::CParticleEffectManager::nextid");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, createlock) == 8, "offsetof NRadEngine::CParticleEffectManager::createlock");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, alloc) == 24, "offsetof NRadEngine::CParticleEffectManager::alloc");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, pools) == 32, "offsetof NRadEngine::CParticleEffectManager::pools");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, activefx) == 64, "offsetof NRadEngine::CParticleEffectManager::activefx");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, deathlist) == 120, "offsetof NRadEngine::CParticleEffectManager::deathlist");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, attachlist) == 176, "offsetof NRadEngine::CParticleEffectManager::attachlist");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, logdelay) == 232, "offsetof NRadEngine::CParticleEffectManager::logdelay");
static_assert(offsetof(::NRadEngine::CParticleEffectManager, _pad0) == 236, "offsetof NRadEngine::CParticleEffectManager::_pad0");
static_assert(sizeof(::NRadEngine::CParticleEffectManager::SPool) == 48, "sizeof NRadEngine::CParticleEffectManager::SPool");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPool, id) == 0, "offsetof NRadEngine::CParticleEffectManager::SPool::id");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPool, poolfull) == 8, "offsetof NRadEngine::CParticleEffectManager::SPool::poolfull");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPool, _pad0) == 12, "offsetof NRadEngine::CParticleEffectManager::SPool::_pad0");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPool, pool) == 16, "offsetof NRadEngine::CParticleEffectManager::SPool::pool");
static_assert(sizeof(::NRadEngine::CParticleEffectManager::SPoolData) == 24, "sizeof NRadEngine::CParticleEffectManager::SPoolData");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPoolData, id) == 0, "offsetof NRadEngine::CParticleEffectManager::SPoolData::id");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPoolData, poolfull) == 8, "offsetof NRadEngine::CParticleEffectManager::SPoolData::poolfull");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPoolData, initialcount) == 12, "offsetof NRadEngine::CParticleEffectManager::SPoolData::initialcount");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPoolData, maxcount) == 16, "offsetof NRadEngine::CParticleEffectManager::SPoolData::maxcount");
static_assert(offsetof(::NRadEngine::CParticleEffectManager::SPoolData, _pad0) == 20, "offsetof NRadEngine::CParticleEffectManager::SPoolData::_pad0");

#include "engine/libs/threading/cspinlockptr.h"
inline void NRadEngine::CParticleEffectManager::ProcessDeathList() {
    CSpinLocker _l(createlock, 0, 1);
    ProcessDeathListInternal();
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CParticleEffectManager::Initialized() const { return alloc != nullptr; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CParticleEffectManager::SPool::SPool() : id(::NRadEngine::CSymbol64((__int64)-1)), poolfull((::NRadEngine::CParticleEffectManager::EPoolFullAction)0) {}
