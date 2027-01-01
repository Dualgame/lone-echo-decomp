#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/threading/clockfreequeue.h"

namespace NRadEngine {
CDeferredMethodQueue::CDeferredMethodQueue() : allocator(0), used(0), invokeimmediate(0)
{
}
}

namespace NRadEngine {
CDeferredMethodQueue::~CDeferredMethodQueue()
{
    Shutdown();
}
}

namespace NRadEngine {
void CDeferredMethodQueue::Initialize(unsigned __int64 maxdeferredcalls, unsigned __int64 buffersize, CAllocator &alloc)
{
    allocator = &alloc;
    CAllocatorSelect as_(allocator);
    functors.Initialize(maxdeferredcalls);
    promises.Initialize(maxdeferredcalls * 2);
    groups.Setup(CMemParmsT<unsigned __int64>(maxdeferredcalls, 0));
    buffer.SetAllocator(*allocator);
    buffer.Attach(allocator->AllocAligned(64, buffersize), buffersize);
    invocationcounter = 0;
    invokeimmediate = 0;
}
}

namespace NRadEngine {
void CDeferredMethodQueue::Shutdown()
{
    if (allocator) {
        CAllocatorSelect select(allocator);
        functors.Shutdown();
        promises.Shutdown();
        allocator->FreeAligned(buffer.Get());
        buffer.Detach();
        allocator = 0;
    }
}
}

namespace NRadEngine {
void CDeferredMethodQueue::InvokeMethods()
{
    ++invokeimmediate;
    used = 0;
    char *functor;
    while (functors.Dequeue(functor)) {
        (*reinterpret_cast<void (**)(CDeferredMethodQueue &, char *)>(functor))(*this, functor + 8);
    }
    ++invocationcounter;
    --invokeimmediate;
}
}
