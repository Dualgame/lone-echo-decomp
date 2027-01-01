#include "nodes/cgpuparticlesystemnode.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgrendertargetallocator.h"
#include "error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/logging/writelog.h"
#include "scene/cparticleeffectmanager.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "essentials/callocator.h"
#include "engine/cengine.h"
#include "essentials/cglobal.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "gs/cgs.h"
#include "nodes/cnode3d.h"
#include "nodes/cphysicsnode.h"
#include "numerics/ctransf.h"
#include "threading/cspinlocker.h"

namespace NRadEngine {
CParticleEffectManager::SPool *CParticleEffectManager::FindPool(CSymbol64 id)
{
    class CComparer {
    public:
        static __int64 Compare(const SPool &pool, CSymbol64 id) { return CompareSimpleTypes<CSymbol64, CSymbol64>::Compare(pool.id, id); }
    };
    if (pools.Used() == 0)
        return 0;
    unsigned __int64 idx;
    if (pools.BinarySearch<CComparer>(id, idx))
        return &pools[idx];
    return 0;
}
}

namespace NRadEngine {

void CParticleEffectManager::AddToPool(SPool &pool, CGPUParticleSystemNode *node)
{
    unsigned __int64 idx;
    if (pool.pool.BinarySearch<CompareSimpleTypes<const CGPUParticleSystemNode *, const CGPUParticleSystemNode *>, const CGPUParticleSystemNode *>(node, idx))
        RAD_ASSERT(false);
    pool.pool.Insert(idx, node);
}
}

namespace NRadEngine {
unsigned int CParticleEffectManager::IsInPool(SPool &pool, const CGPUParticleSystemNode *node)
{
    unsigned __int64 idx;
    return pool.pool.BinarySearch<CompareSimpleTypes<const CGPUParticleSystemNode *, const CGPUParticleSystemNode *> >(node, idx);
}
}

namespace NRadEngine {
CGPUParticleSystemNode *CParticleEffectManager::PoolAlloc(SPool &pool)
{
    CGPUParticleSystemNode *oldestused = 0;
    for (unsigned __int64 i = 0; i < pool.pool.Used(); ++i) {
        CGPUParticleSystemNode *temp = pool.pool[i];
        if (!temp->Initialized())
            return temp;
        if (!oldestused || oldestused->ParticleEffect().EffectTime() < temp->ParticleEffect().EffectTime())
            oldestused = temp;
    }
    const unsigned int full = pool.pool.Full();
    if (full) {
        unsigned int warn = 0;
        if (!logdelay) {
            warn = 1;
            logdelay = 5;
        }
        switch (pool.poolfull) {
        default:
            if (warn)
                do {
                    NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to allocate particle effect %s from pool. Pool is full", pool.id.String());
                } while (0);
            return 0;
        case eEvictOld:
            if (warn)
                do {
                    NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to allocate particle effect %s from pool. Pool is full", pool.id.String());
                } while (0);
            RAD_ASSERT(oldestused != 0);
            OutputError(oldestused->Shutdown(), NWriteLog::eError);
            return oldestused;
        case eAllocNew:
            break;
        }
    }
    CAllocatorSelect allocsel_(alloc);
    CGPUParticleSystemNode *newnode = RAD_NEW_IN_(*alloc, CGPUParticleSystemNode)(CGPUParticleSystemNode::DefaultInit());
    if (OutputError(newnode->Load(pool.id), NWriteLog::eError)) {
        RAD_DELETE_IN_(*alloc, newnode);
        newnode = 0;
    }
    if (!full && newnode)
        AddToPool(pool, newnode);
    return newnode;
}
}

namespace NRadEngine {
CGPUParticleSystemNode *CParticleEffectManager::Alloc(CSymbol64 asset)
{
    CGPUParticleSystemNode *inst = 0;
    SPool *pool = FindPool(asset);
    if (pool)
        inst = PoolAlloc(*pool);
    if (!inst) {
        CAllocatorSelect allocsel_(alloc);
        inst = RAD_NEW_IN_(*alloc, CGPUParticleSystemNode)(CGPUParticleSystemNode::DefaultInit());
        if (OutputError(inst->Load(asset), NWriteLog::eError)) {
            RAD_DELETE_IN_(*alloc, inst);
            return 0;
        }
    }
    return inst;
}
}

namespace NRadEngine {
void CParticleEffectManager::Free(CGPUParticleSystemNode *inst)
{
    RAD_ASSERT(inst != 0);
    RAD_ASSERT(inst->Initialized());
    CAllocatorSelect allocsel_(alloc);
    SPool *pool = FindPool(inst->ParticleEffect().AssetID());
    if (pool && IsInPool(*pool, inst)) {
        OutputError(inst->Shutdown(), NWriteLog::eError);
        return;
    }
    OutputError(inst->UnloadAndShutdown(), NWriteLog::eError);
    RAD_DELETE_IN_(*alloc, inst);
}
}

namespace NRadEngine {
void CParticleEffectManager::ProcessDeathListInternal()
{
    for (unsigned __int64 i = 0; i < deathlist.Used(); ++i) {
        CGPUParticleSystemNode *node = deathlist[i];
        node->Hide();
        node->LinkToParent(0);
        Free(node);
    }
    deathlist.SetUsed(0);
}
}

namespace NRadEngine {
void CParticleEffectManager::Initialize(CAllocator *allocator) {
    alloc = allocator;
    if (!alloc)
        alloc = CMemoryContext::CurrentPtr();
    activefx.SetAllocator(*alloc);
    deathlist.SetAllocator(*alloc);
    attachlist.SetAllocator(*alloc);
}
}

namespace NRadEngine {
void CParticleEffectManager::Shutdown() {
    ResetPools();
    attachlist.Reset();
    for (unsigned __int64 i = 0; i < deathlist.Used(); ++i)
        Free(deathlist[i]);
    deathlist.Reset();
    for (unsigned __int64 i = 0; i < activefx.Used(); ++i)
        Free(activefx[i]);
    activefx.Reset();
    alloc = 0;
}
}

namespace NRadEngine {

void CParticleEffectManager::Update()
{
    if (logdelay)
        --logdelay;
    CSpinLocker _l(createlock, 0, 1);
    for (unsigned __int64 i = 0; i < attachlist.Used(); ++i) {
        CPair<CGPUParticleSystemNode *, CNode3D *> &entry = attachlist[i];
        entry.first->LinkToParent(entry.second);
        entry.first->Show();
    }
    attachlist.SetUsed(0);
    ProcessDeathListInternal();
}
}

namespace NRadEngine {
void CParticleEffectManager::ResetPools()
{
    for (unsigned __int64 i = 0; i < pools.Used(); ++i) {
        SPool &pool = pools[i];
        for (unsigned __int64 j = 0; j < pool.pool.Used(); ++j) {
            CGPUParticleSystemNode *node = pool.pool[j];
            if (node->ParticleEffect().Initialized())
                continue;
            OutputError(node->Unload(), NWriteLog::eError);
            CAllocator *current = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(alloc);
            alloc->Free(CMemory::Destruct(node));
            CMemoryContext::SetCurrent(current);
        }
        pool.pool.Reset(0);
    }
    pools.Reset(0);
}
}

namespace NRadEngine {
const CParticleEffectNodeHandle CParticleEffectManager::CreateEffect(CSymbol64 asset, const CTransfQS &transform, CNode3D *attachnode, unsigned int defaultattach)
{
    if (!CGS::Initialized())
        return CParticleEffectNodeHandle(0);
    CSpinLocker _l(createlock, 0, 1);
    CGPUParticleSystemNode *node = Alloc(asset);
    if (node == 0)
        return CParticleEffectNodeHandle(0);
    CTransfQS worldtrans = transform;
    if (defaultattach) {
        if (attachnode == 0) {
            CGlobal<CEngine> engine(0);
            attachnode = engine->RootNode3D();
            CTransfQ invroot(C3Vector(0.0f), CQuaternion(), 1.0f);
            attachnode->ComputeWorldToLocal(invroot);
            worldtrans.Prepend(CTransfQS(invroot));
        } else {
            CTransfQ parenttrans(C3Vector(0.0f), CQuaternion(), 1.0f);
            attachnode->ComputeLocalToWorld(parenttrans);
            worldtrans.Append(parenttrans);
        }
    }
    if (OutputError(node->Initialize(worldtrans), NWriteLog::eError)) {
        Free(node);
        return CParticleEffectNodeHandle(0);
    }
    unsigned __int64 idx;
    if (activefx.BinarySearch<CompareSimpleTypes<const CGPUParticleSystemNode *, const CGPUParticleSystemNode *> >((const CGPUParticleSystemNode *const &)node, idx))
        RAD_ASSERT(0);
    activefx.Insert(idx, node, 1);
    node->ParticleEffect().SetId(nextid++);
    node->ParticleEffect().SetVisible(1);
    node->SetT(transform.T());
    node->SetQ(transform.Q());
    node->SetS(transform.S());
    node->SetNoParentDelete(1);
    if (defaultattach)
        attachlist.Grow(CPair<CGPUParticleSystemNode *, CNode3D *>(node, attachnode));
    return CParticleEffectNodeHandle(node);
}
}

namespace NRadEngine {
unsigned int CParticleEffectManager::DestroyEffect(const CParticleEffectNodeHandle &effect)
{
    CSpinLocker _l(createlock, 0, 1);
    CGPUParticleSystemNode *node = effect.Get();
    unsigned __int64 idx;
    if (!activefx.BinarySearch<CompareSimpleTypes<const CGPUParticleSystemNode *, const CGPUParticleSystemNode *>, const CGPUParticleSystemNode *>(node, idx))
        return 0;
    activefx.Remove(idx, 1);
    for (unsigned __int64 i = 0; i < attachlist.Used(); ++i) {
        if (attachlist[i].first == node) {
            attachlist.Remove(i, 1);
            --i;
        }
    }
    node->ParticleEffect().SetVisible(0);
    deathlist.Grow(node);
    return 1;
}
}

namespace NRadEngine {
unsigned int CParticleEffectManager::DestroyEffect(CParticleEffectNodeHandle &effect)
{
    if (!DestroyEffect(const_cast<const CParticleEffectNodeHandle &>(effect)))
        return 0;
    effect = CParticleEffectNodeHandle(0);
    return 1;
}
}
