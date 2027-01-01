#include "engine/libs/network/cnetstreambuffer.h"
#include "error/cerrmsg.h"
#include "essentials/cmemory.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CNetStreamBuffer::CNetStreamBuffer() : frontptr(nullptr), used(0) {}

namespace NRadEngine {
int CNetStreamBuffer::Initialize(unsigned __int64 buffersize, CAllocator *allocator) {
    RAD_ASSERT(buffer.Get() == nullptr && buffer.Size() == 0);
    RAD_ASSERT(buffersize > 0 && allocator != nullptr);
    buffer = CHeapArray<unsigned char, 0>(buffersize, allocator);
    frontptr = buffer.GetString();
    used = 0;
    if (buffer.Get() == nullptr)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cnetstreambuffer.cpp", 0x4f, RAD_SYM("allocation failure"), "failed to allocate %tu bytes for net stream buffer", buffersize));
    return 0;
}
}

namespace NRadEngine {
int CNetStreamBuffer::Append(const char *data, unsigned __int64 size)
{
    if (used + size > buffer.count)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cnetstreambuffer.cpp", 100, RAD_SYM("RAD:CODE ERROR"), "unable to allocate %tu bytes from net stream buffer", size);
    unsigned __int64 appendsize = (char *)buffer.entries - frontptr + buffer.count;
    if (appendsize <= used) {
        CMemory::Copy(buffer.entries + used - appendsize, data, size);
    } else {
        appendsize -= used;
        if (appendsize >= size) {
            CMemory::Copy(frontptr + used, data, size);
        } else {
            CMemory::Copy(frontptr, data, appendsize);
            CMemory::Copy(buffer.entries, data + appendsize, size - appendsize);
        }
    }
    used += size;
    return 0;
}
}

namespace NRadEngine {
void CNetStreamBuffer::Terminate()
{
    buffer.Reset();
    frontptr = 0;
    used = 0;
}
void CNetStreamBuffer::Read(char *dest, unsigned __int64 size) const
{
    const unsigned __int64 firstsize = CMath::Min(size, ContiguousSize());
    CMemory::Copy(dest, frontptr, firstsize);
    if (size - firstsize)
        CMemory::Copy(dest + firstsize, buffer.Get(), size - firstsize);
}
void CNetStreamBuffer::Free(unsigned __int64 count)
{
    if (count >= used) {
        frontptr = (char *)buffer.Get();
        used = 0;
        return;
    }
    used -= count;
    const unsigned __int64 contiguous = ContiguousSize();
    if (count >= contiguous)
        frontptr = (char *)buffer.Get() + (count - contiguous);
    else
        frontptr += count;
}
}
