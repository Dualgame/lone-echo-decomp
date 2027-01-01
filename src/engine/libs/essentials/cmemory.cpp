#include <string.h>
#include "types.h"
#include "essentials/cmemory.h"
#include "engine/libs/essentials/utils.h"

namespace NRadEngine {

void *CMemory::Fill32(void *dst, unsigned int pattern, unsigned __int64 count)
{
    unsigned __int64 n = count >> 2;
    unsigned int *d = (unsigned int *)dst;
    for (unsigned __int64 i = 0; i < n; ++i)
        d[i] = pattern;

    const unsigned __int64 r = count & 3;
    if (r > 0)
        memcpy((unsigned char *)dst + n, &pattern, r);

    return dst;
}

__int64 CMemory::Compare(const void *ptr1, const void *ptr2, unsigned __int64 size)
{
    return memcmp(ptr1, ptr2, size);
}

}
