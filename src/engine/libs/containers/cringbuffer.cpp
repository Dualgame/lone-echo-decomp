#include "engine/libs/essentials/csymbol.h"
#include "essentials/padding.h"
#include "containers/cringbuffer.h"

namespace NRadEngine {

static inline unsigned __int64 align(unsigned __int64 x, unsigned __int64 a) { return (0 - x) & (a - 1); }

unsigned int CRingBuffer::AttemptAllocToSeam()
{
    Free();

    if (back == mem || (front <= back && front != mem)) {
        back = mem;
        return 1;
    }
    return 0;
}

char *CRingBuffer::AttemptAllocContig(unsigned __int64 sz, unsigned __int64 alignment, EAllocationResult *result)
{
    Free();

    unsigned __int64 pad = align((unsigned __int64)back, alignment);
    sz += pad;

    if (sz >= size) {
        if (result)
            *result = eAllocationRequestTooLarge;
        return 0;
    }

    if (sz > (unsigned __int64)(end - back)) {
        if (result)
            *result = (front != mem && front <= back) ? eAllocationHitMemorySeam : eAllocationQueueIsFull;
        return 0;
    }

    if ((front > back && sz >= (unsigned __int64)(front - back)) || (sz == (unsigned __int64)(end - back) && front == mem)) {
        if (result)
            *result = eAllocationQueueIsFull;
        return 0;
    }

    char *ans = back + pad;
    back += sz;

    if (result)
        *result = eAllocationSuccess;

    return ans;
}

}

namespace NRadEngine {
char *CRingBuffer::AttemptAlloc(unsigned __int64 sz, unsigned __int64 alignment, EAllocationResult *result)
{
    EAllocationResult res;
    char *p = AttemptAllocContig(sz, alignment, &res);
    if (res == eAllocationHitMemorySeam) {
        AttemptAllocToSeam();
        p = AttemptAllocContig(sz, alignment, &res);
    }

    if (result)
        *result = res;

    return p;
}
}

namespace NRadEngine {
CRingBuffer::CRingBuffer() : size(0), mem(0), end(0), front(0), back(0), firstbarrier(0), lastbarrier(0), tag(0), locked(0)
{
}
}
namespace NRadEngine {

CRingBuffer::~CRingBuffer()
{
}
}

namespace NRadEngine {
void CRingBuffer::Attach(void *mem_, unsigned __int64 size_, unsigned int dmatag_)
{
    size = size_; mem = (char *)mem_; end = mem + size;
    firstbarrier = lastbarrier = 0;
    dmatag = dmatag_; front = back = mem;
}
}

namespace NRadEngine {
void CRingBuffer::Detach()
{
    front = back = end = mem = 0;
    firstbarrier = lastbarrier = 0;
    size = 0;
}
}
