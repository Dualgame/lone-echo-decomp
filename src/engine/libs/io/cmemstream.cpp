#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "essentials/centity.h"
#include "essentials/cstream.h"
#include "io/cmemstream.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cmemstream.cpp"

namespace NRadEngine {
int CMemStream::SetSize(unsigned __int64 totalsize) {
    if (totalsize > sz)
        return CErrMsg::CreateAndAddError(RAD_SRC, 21, RAD_SYM("RAD:CODE ERROR"), "Can't increase size of memstream after creation");
    if (offset > (__int64)totalsize)
        offset = totalsize;
    return 0;
}
}

namespace NRadEngine {

int CMemStream::Attach(char *&attachptr, __int64 size) {
    if (!sz)
        return CErrMsg::CreateAndAddError(RAD_SRC, 34, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
    if (!mem)
        return CErrMsg::CreateAndAddError(RAD_SRC, 37, RAD_SYM("RAD:CODE ERROR"), "Stream has a null memory pointer");
    if (offset + size > (__int64)sz)
        return CErrMsg::CreateAndAddError(RAD_SRC, 40, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
    if (!IsPersistent())
        return AddErrorImpl(CBasicErr(RAD_SRC, 43, RAD_SYM("IO: Stream is not persistent - can't attach")));
    attachptr = mem + offset;
    offset += size;
    return 0;
}

int CMemStream::Read(unsigned __int64 *count, char *buffer, unsigned int reportend) {
    if (*count) {
        if (!sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 63, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
        if (!mem)
            return CErrMsg::CreateAndAddError(RAD_SRC, 66, RAD_SYM("RAD:CODE ERROR"), "Stream has a null memory pointer");
        if (offset + *count > sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 69, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
        CMemory::Copy(buffer, mem + offset, *count);
        offset += *count;
    }
    return 0;
}

int CMemStream::Read(unsigned __int64 count, char *buffer, unsigned int reportend) {
    if (count) {
        if (!sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 83, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
        if (!mem)
            return CErrMsg::CreateAndAddError(RAD_SRC, 86, RAD_SYM("RAD:CODE ERROR"), "Stream has a null memory pointer");
        if (offset + count > sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 89, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
        CMemory::Copy(buffer, mem + offset, count);
        offset += count;
    }
    return 0;
}

}
namespace NRadEngine {
int CMemStream::Write(unsigned __int64 count, const char *buffer) {
    if (count) {
        if (!sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 108, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
        if (!mem)
            return CErrMsg::CreateAndAddError(RAD_SRC, 111, RAD_SYM("RAD:CODE ERROR"), "Stream has a null memory pointer");
        if (offset + count > sz)
            return CErrMsg::CreateAndAddError(RAD_SRC, 114, RAD_SYM("RAD:CODE ERROR"),
                                              "Memory stream doesn't have enough memory to write to");
        CMemory::Copy(mem + offset, buffer, count);
        offset += count;
    }
    return 0;
}
}
namespace NRadEngine {

}
