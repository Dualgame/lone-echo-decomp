#pragma once
#include "essentials/callocator.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

namespace NWriteLog {
enum ELogLevel : int { eDebug = 1, eInfo = 2, eWarning = 4, eError = 8, eDefault = 14, eAny = 15 };
void WriteLog(ELogLevel, unsigned __int64, const char *, ...);
void WriteLog(ELogLevel, const char *, ...);
}

enum EBaseAllocators : int {
    eSystemAllocator = 0, eGpuAllocator = 1, eTextureAllocator = 2, eSharedAllocator = 3, eExternalAllocator = 4,
    eSystemPagedAllocator = 5, eGpuPagedAllocator = 6, eFlexiblePagedAllocator = 7, eGpuStackAllocator = 8,
    eFastGpuStackAllocator = 9, eNumBaseAllocators = 10
};

class CSpinLock;
struct SSharedAllocatorInterface;

struct SMemoryContextData {
    CAllocator *baseallocators[10];
    CSpinLock *lock;
    SSharedAllocatorInterface *sharedallocator;
};
static_assert(sizeof(::NRadEngine::SMemoryContextData) == 96, "sizeof NRadEngine::SMemoryContextData");

class CMemoryContext {
private:
    static SMemoryContextData localcontext;
    static CSpinLock locallock;
    static SMemoryContextData *context;
    static void Validate(SMemoryContextData *);
    CMemoryContext();
public:
    static void Initialize(SSharedAllocatorInterface *);
    static void Initialize(SMemoryContextData *);
    static void SetBaseAllocators(CAllocator *(&)[10]);
    static void Shutdown();
    static CAllocator &Current();
    static CAllocator *CurrentPtr();
    static CAllocator &Allocator(EBaseAllocators type) {
        if (!context) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to use memory context before it's initialized!"); } while (0);
            __debugbreak();
        }
        RAD_ASSERT(type < eNumBaseAllocators);
        RAD_ASSERT(context->baseallocators[type]);
        return *context->baseallocators[type];
    }
    static CAllocator &System() { return Allocator(eSystemAllocator); }
    static CAllocator &Gpu();
    static CAllocator &Texture();
    static CAllocator &Shared();
    static CAllocator &External();
    static CAllocator &SystemPaged() { return Allocator(eSystemPagedAllocator); }
    static CAllocator &GpuPaged() { return Allocator(eGpuPagedAllocator); }
    static CAllocator &FlexiblePaged();
    static CAllocator &GpuStack();
    static CAllocator &FastGpuStack();
    static CSpinLock &Lock();
    static SSharedAllocatorInterface &DefaultSharedAllocator();
    static CAllocator *BaseAllocator(unsigned __int64);
    static SMemoryContextData *Context();
    static SMemoryContextData *ContextUnsafe();
    static void SetCurrent(CAllocator *);
};
static_assert(sizeof(::NRadEngine::CMemoryContext) == 1, "sizeof NRadEngine::CMemoryContext");
inline SMemoryContextData *CMemoryContext::Context() { return context; }
inline SMemoryContextData *CMemoryContext::ContextUnsafe() { return context; }

inline CSpinLock &CMemoryContext::Lock() { RAD_ASSERT(context); RAD_ASSERT(context->lock); return *context->lock; }
inline SSharedAllocatorInterface &CMemoryContext::DefaultSharedAllocator() {
    RAD_ASSERT(context);
    RAD_ASSERT(context->sharedallocator);
    return *context->sharedallocator;
}

}
namespace NRadEngine {
inline CAllocator & CMemoryContext::Gpu() { return Allocator(eGpuAllocator); }
}

namespace NRadEngine {
inline CAllocator & CMemoryContext::Texture() {
    return Allocator(eTextureAllocator);
}
}

#ifndef RAD_NEW_IN_
#define RAD_NEW_IN_(A, T) new ((A).Alloc(sizeof(T))) T
#endif
#ifndef RAD_NEW
#define RAD_NEW(T) RAD_NEW_IN_(::NRadEngine::CMemoryContext::Current(), T)
#endif
#ifndef RAD_DELETE_IN_
#define RAD_DELETE_IN_(A, p) do { ::NRadEngine::CAllocator &old___ = ::NRadEngine::CMemoryContext::Current(); ::NRadEngine::CMemoryContext::SetCurrent(&(A)); \
    (A).Free(::NRadEngine::CMemory::Destruct(p)); ::NRadEngine::CMemoryContext::SetCurrent(&old___); } while (0)
#endif
#ifndef RAD_DELETE
#define RAD_DELETE(p) RAD_DELETE_IN_(::NRadEngine::CMemoryContext::Current(), p)
#endif
#ifndef RAD_NEW_ARRAY_IN_
#define RAD_NEW_ARRAY_IN_(A, T, n) ::NRadEngine::CMemory::ConstructArray<T>((A).Alloc(sizeof(T) * (n) + 4), (n))
#define RAD_DELETE_ARRAY_IN_(A, p) do { ::NRadEngine::CAllocator &old___ = ::NRadEngine::CMemoryContext::Current(); ::NRadEngine::CMemoryContext::SetCurrent(&(A)); \
    (A).Free(::NRadEngine::CMemory::DestructArray(p)); ::NRadEngine::CMemoryContext::SetCurrent(&old___); } while (0)
#define RAD_NEW_ARRAY(T, n) RAD_NEW_ARRAY_IN_(::NRadEngine::CMemoryContext::Current(), T, n)
#define RAD_DELETE_ARRAY(p) RAD_DELETE_ARRAY_IN_(::NRadEngine::CMemoryContext::Current(), p)
#endif

namespace NRadEngine {
inline CAllocator &CMemoryContext::Shared() { return Allocator(eSharedAllocator); }
}

namespace NRadEngine {
inline CAllocator &CMemoryContext::External() { return Allocator(eExternalAllocator); }
}

namespace NRadEngine {
inline CAllocator &CMemoryContext::FastGpuStack() { return Allocator(eFastGpuStackAllocator); }
}

namespace NRadEngine {
inline CAllocator &CMemoryContext::GpuStack() { return Allocator(eGpuStackAllocator); }
}
