#include <string.h>
#include "essentials/cmemory.h"

namespace NRadEngine {

void *CMemory::Copy(void *dst, const void *src, unsigned __int64 count)
{
    if (count) {
        memcpy(dst, src, count);
        return dst;
    }
    return 0;
}

void *CMemory::Move(void *dst, const void *src, unsigned __int64 count)
{
    if (count)
        return memmove(dst, src, count);
    return 0;
}

void *CMemory::Fill(void *dst, unsigned char pattern, unsigned __int64 count)
{
    if (count) {
        memset(dst, pattern, count);
        return dst;
    }
    return 0;
}

void CMemory::SetProtection(const void * , unsigned __int64 , unsigned __int64 )
{
}

}
