#include "gs/cgrendertargetallocator.h"
#include "essentials/callocator.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {
extern const unsigned __int64 kRenderTargetResidentMemory;
extern const unsigned __int64 kRenderTargetVolatileMemory;
extern const unsigned __int64 kRenderTargetTempMemory;
extern const unsigned __int64 kRenderTargetFastMemory;
extern const unsigned __int64 kRenderTargetFastVolatileMemory;
static const int kBucketPools[kNumRTBuckets] = {
    eRTPoolNone, eRTPoolVolatile, eRTPoolVolatile, eRTPoolVolatile, eRTPoolVolatile, eRTPoolTemp, eRTPoolTemp, eRTPoolTemp, eRTPoolTemp,
    eRTPoolFastMem, eRTPoolFastMemVolatile, eRTPoolFastMemVolatile, eRTPoolFastMemVolatile, eRTPoolFastMemVolatile, eRTPoolFastMemVolatile };

unsigned __int64 AllocSize(ERenderTargetPool pool)
{
    static const unsigned __int64 kBudgets[kNumRTPools] = { kRenderTargetResidentMemory, kRenderTargetVolatileMemory, kRenderTargetTempMemory,
                                                            kRenderTargetFastMemory, kRenderTargetFastVolatileMemory };
    RAD_ASSERT(pool < kNumRTPools);
    return kBudgets[pool];
}
}
namespace NRadEngine {
CGRenderTargetAllocator::CGRenderTargetAllocator() : baseallocator(nullptr), fastallocator(nullptr), pools()
{
}
}
namespace NRadEngine {
CGRenderTargetAllocator::~CGRenderTargetAllocator() { Shutdown(); }
}
namespace NRadEngine {

}

namespace NRadEngine {
static const char *kPoolNames[kNumRTPools] = { "RT Pool - None", "RT Pool - Volatile", "RT Pool - Temp", "RT Pool - Fast", "RT Pool - Fast Volatile" };
static const char *kBucketNames[kNumRTBuckets] = {
    "None", "Volatile (Prepass)", "Volatile (Main)", "Volatile (Outlines)", "Volatile (Post)", "Temp (Prepass)", "Temp (Shadow Maps)", "Temp (Main)", "Temp (Post)", "Fast Memory",
    "Fast Memory Volatile (Shadow)", "Fast Memory Volatile (Prepass)", "Fast Memory Volatile (Cascade)", "Fast Memory Volatile (Main)", "Fast Memory Volatile (Post)" };
static const char *kBucketAllocNames[kNumRTBuckets] = {
    "RT Bucket - None", "RT Bucket - Volatile (Prepass)", "RT Bucket - Volatile (Main)", "RT Bucket - Volatile (Outlines)", "RT Bucket - Volatile (Post)",
    "RT Bucket - Temp (Prepass)", "RT Bucket - Temp (Shadow Maps)", "RT Bucket - Temp (Main)", "RT Bucket - Temp (Post)", "RT Bucket - Fast Mem",
    "RT Bucket - Fast Vol. (Shadow)", "RT Bucket - Fast Vol. (Prepass)", "RT Bucket - Fast Vol. (Cascade)", "RT Bucket - Fast Vol. (Main)", "RT Bucket - Fast Vol. (Post)" };
void CGRenderTargetAllocator::Initialize(CAllocator *gpualloc, CAllocator *fastgpualloc)
{
    RAD_ASSERT(gpualloc != nullptr);
    RAD_ASSERT(fastgpualloc != nullptr);
    baseallocator = gpualloc;
    fastallocator = fastgpualloc;
    for (unsigned int i = 0; i < (unsigned int)kNumRTPools; ++i) {
        SPool &pool = pools[i];
        const unsigned __int64 size = AllocSize((ERenderTargetPool)i);
        CAllocator &allocator = i >= (unsigned int)eRTPoolFastMemStart ? *fastgpualloc : *gpualloc;
        CreatePool(pool, allocator, size);
    }
    for (unsigned int i = 0; i < (unsigned int)kNumRTBuckets; ++i) {
        const int poolidx = kBucketPools[i];
        SPool &pool = pools[poolidx];
        if (!pool.base)
            continue;
        bucketallocators[i].Initialize(pool.base, pool.size, 0, kBucketAllocNames[i], 0);
    }
}
}

void NRadEngine::CGRenderTargetAllocator::Shutdown()
{
    for (unsigned int i = 0; i < (unsigned int)kNumRTBuckets; ++i)
    {
        if (!pools[kBucketPools[i]].base)
            continue;
        bucketallocators[i].Shutdown();
    }

    for (unsigned int i = 0; i < (unsigned int)kNumRTPools; ++i)
    {
        CAllocator &allocator = (i >= (unsigned int)eRTPoolFastMemStart) ? *fastallocator : *baseallocator;
        DestroyPool(pools[i], allocator);
    }

    baseallocator = 0;
    fastallocator = 0;
}

namespace NRadEngine {
SGRTAllocator CGRenderTargetAllocator::BucketAllocator(ERenderTargetBucket bucket)
{
    SGRTAllocator result;
    result.allocator = &bucketallocators[bucket];
    return result;
}
}

namespace NRadEngine {
void CGRenderTargetAllocator::FreeAll()
{
    for (unsigned __int64 i = 0; i < 15; ++i)
        bucketallocators[i].used = 0;
}
}

#include "essentials/cmemorycontext.h"
#include "numerics/cmath.h"
namespace NRadEngine {
unsigned __int64 RenderTargetMemorySize()
{
    unsigned __int64 size = 0;
    for (unsigned __int64 i = 0; i < eRTPoolFastMemStart; ++i)
        size += AllocSize((ERenderTargetPool)i);
    return size;
}
unsigned __int64 RenderTargetFastMemorySize()
{
    unsigned __int64 size = 0;
    for (unsigned __int64 i = eRTPoolFastMemStart; i < kNumRTPools; ++i)
        size += AllocSize((ERenderTargetPool)i);
    return size;
}
void CGRenderTargetAllocator::WriteAllocations() const
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "=============================================================================="); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "RT Allocator, size: %llu fast mem size: %llu", RenderTargetMemorySize() >> 20, RenderTargetFastMemorySize() >> 20); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "=============================================================================="); } while (0);
    unsigned __int64 maxused[kNumRTPools] = {};
    for (unsigned int i = 0; i < (unsigned int)kNumRTBuckets; ++i) {
        const unsigned __int64 poolidx = kBucketPools[i];
        const SPool &pool = pools[poolidx];
        unsigned __int64 used = bucketallocators[i].Used();
        const unsigned __int64 available = bucketallocators[i].Available();
        used = (unsigned __int64)CMath::Ceil(used / 1048576.0f);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Bucket %s: size %lluMB, used mem %lluMB, free mem %lluMB", kBucketNames[i], pool.size >> 20, used, available >> 20); } while (0);
        maxused[poolidx] = CMath::Max(maxused[poolidx], used);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "------------------------------------------------------------------------------"); } while (0);
    for (unsigned int i = 0; i < (unsigned int)kNumRTPools; ++i) {
        const unsigned __int64 size = AllocSize((ERenderTargetPool)i) >> 20;
        const unsigned __int64 available = size - maxused[i];
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Max used for %s: %lluMB (%lluMB free)", kPoolNames[i], maxused[i], available); } while (0);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "=============================================================================="); } while (0);
}
}
