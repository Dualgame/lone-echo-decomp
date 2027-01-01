#include "essentials/cmemorycontext.h"
#include "essentials/memorytypes.h"
#include "threading/cthreaddata.h"
namespace NRadEngine {
inline void CMemoryContext::Validate(SMemoryContextData *contextdata)
{
    if (contextdata->sharedallocator)
        contextdata->sharedallocator->Validate();
}
CAllocator &CMemoryContext::Current()
{
    return CThreadData<CAllocator, 0>::Instance_();
}
CAllocator *CMemoryContext::CurrentPtr()
{
    CAllocator *inst = CThreadData<CAllocator, 0>::Instance(); return inst;
}
void CMemoryContext::Initialize(SSharedAllocatorInterface *defaultallocator)
{
    CThreadData<CAllocator, 0>::SelectInstance(0);
    for (unsigned __int64 i = 0; i < eNumBaseAllocators; ++i) localcontext.baseallocators[i] = 0;
    localcontext.sharedallocator = defaultallocator;
    localcontext.lock = &locallock;
    context = &localcontext;
}
void CMemoryContext::SetBaseAllocators(CAllocator *(&baseallocators)[10])
{
    for (unsigned __int64 i = 0; i < eNumBaseAllocators; ++i)
        localcontext.baseallocators[i] = baseallocators[i];
    CThreadData<CAllocator, 0>::SelectInstance(localcontext.baseallocators[0]);
    Validate(context);
}
void CMemoryContext::Shutdown()
{
    context = 0;
    localcontext.sharedallocator = 0;
    for (unsigned __int64 i = 0; i < eNumBaseAllocators; ++i) localcontext.baseallocators[i] = 0;
    CThreadData<CAllocator, 0>::SelectInstance(0);
}
void CMemoryContext::SetCurrent(CAllocator *allocator)
{
    CThreadData<CAllocator, 0>::SelectInstance(allocator);
}
}

#include "engine/libs/threading/cspinlock.h"
namespace NRadEngine {
SMemoryContextData CMemoryContext::localcontext;
SMemoryContextData *CMemoryContext::context;
CSpinLock CMemoryContext::locallock;
}
