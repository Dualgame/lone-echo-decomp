#include "types.h"
#include "essentials/ccomputesizestream.h"
#include "essentials/cstream.h"

namespace NRadEngine {

int CComputeSizeStream::SetPos(CStream::EPosMode mode, __int64 offset)
{
    if (mode == eFromStart)
        pos = offset;
    else if (mode == eFromEnd)
        pos = size + offset;
    else if (mode == eFromCurrent)
        pos += offset;

    return 0;
}

int CComputeSizeStream::Write(unsigned __int64 count, const char * )
{
    pos += count;
    if (size < pos)
        size = pos;

    if (size > maxsize)
        maxsize = size;

    return 0;
}

int CComputeSizeStream::Attach(char *& , __int64 )
{
    return 0;
}

}

namespace NRadEngine {
int CComputeSizeStream::Read(unsigned __int64 *, char *, unsigned int) { return 0; }
int CComputeSizeStream::Read(unsigned __int64, char *, unsigned int) { return 0; }
}
