#include "engine/libs/network/cnetstreamdefragmenter.h"
#include "engine/libs/containers/carrayview.h"
#include "engine/libs/containers/ctemptable.h"
#define RAD_ERRORMACROS_TRACE_ONLY
#include "engine/libs/error/errormacros.h"
#undef RAD_ERRORMACROS_TRACE_ONLY
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
CNetStreamDefragmenter::CNetStreamDefragmenter() : recvfn(nullptr), recvlen(0)
{
}
}

namespace NRadEngine {
int CNetStreamDefragmenter::DefragmentCommit(unsigned __int64 size)
{
    if (size > 0) {
        buffer.IncrementUsed(size);
        RAD_RETURN_ON_ERROR(DefragmentExternal(CArrayView<unsigned char, 0>(static_cast<unsigned char *>(nullptr), 0)));
    }
    return 0;
}
}
namespace NRadEngine {
int CNetStreamDefragmenter::DefragmentExternal(const CArrayView<unsigned char, 0> &data)
{
    RAD_ASSERT(recvlen == 0 || recvfn != 0);
    char *src = data.GetString();
    unsigned __int64 remaining = data.Used();
    for (;;) {
        const unsigned __int64 requested = recvlen;
        unsigned __int64 len = recvlen == (unsigned __int64)-1 ? buffer.Used() + remaining : recvlen;
        unsigned __int64 buffered = CMath::Min(buffer.Used(), len);
        unsigned __int64 external = len - buffered;
        if (remaining < external)
            break;
        if (recvlen > 0 && len == 0)
            break;

        CTempArray<unsigned char, 0> temp;
        char *ptr;
        if (buffer.Used() > 0) {
            if (buffer.ContiguousSize() >= len) {
                if (external > 0) {
                    RAD_RETURN_ON_ERROR(buffer.Append(src, external));
                    src += external;
                    buffered += external;
                    remaining -= external;
                    external = 0;
                }
                ptr = buffer.Front();
            } else {
                temp = CTempArray<unsigned char, 0>(len);
                buffer.Read(temp.GetString(), buffered);
                CMemory::Copy(temp.Get() + buffered, src, external);
                ptr = temp.GetString();
            }
        } else {
            ptr = src;
        }
        RAD_ASSERT(ptr != nullptr || len == 0);

        RAD_RETURN_ON_ERROR(recvfn(ptr, len));
        if (len == (unsigned __int64)-1)
            break;
        if (requested == (unsigned __int64)-1 && len == 0)
            break;

        buffered = CMath::Min(buffered, len);
        external = len - buffered;
        buffer.Free(buffered);
        src += external;
        remaining -= external;
    }

    if (remaining > 0) {
        RAD_ASSERT(buffer.Used() + remaining <= buffer.Size());
        RAD_CHECK_RETURN(buffer.Append(src, remaining));
    }
    return 0;
}
}
