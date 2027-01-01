#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "essentials/centity.h"
#include "essentials/cstream.h"
#include "io/cmemblockstream.h"
#include "containers/cmemblock.h"

#if RAD_IO_MEMBLOCKSTREAM_EMPTY_GUARD
#define RAD_SRC "d:/projects_rad15/rad/dev/src/engine/libs/io/cmemblockstream.cpp"
#else
#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cmemblockstream.cpp"
#endif

namespace NRadEngine {

int CMemBlockStream::SetSize(unsigned __int64 totalsize) {
    block->Resize(totalsize, 1);
    blockmem = block->GetString();
    blocksize = totalsize;
    if (pos > totalsize)
        pos = totalsize;
    return 0;
}

}
namespace NRadEngine {
int CMemBlockStream::Attach(char *&attachptr, __int64 size) {
    if (!block)
        return CErrMsg::CreateAndAddError(RAD_SRC, 35, RAD_SYM("RAD:CODE ERROR"), "Stream has no memblock assigned");
    if (pos + size > blocksize)
        return CErrMsg::CreateAndAddError(RAD_SRC, 38, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
    if (!IsPersistent())
        return AddErrorImpl(CBasicErr(RAD_SRC, 41, RAD_SYM("IO: Stream is not persistent - can't attach")));
    attachptr = blockmem + pos;
    pos += size;
    return 0;
}
}
namespace NRadEngine {

int CMemBlockStream::Read(unsigned __int64 *count, char *buffer, unsigned int reportend) {
    if (*count) {
#if RAD_IO_MEMBLOCKSTREAM_EMPTY_GUARD
        if (!blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 60, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
        if (pos + *count > blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 63, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
#else
        if (pos + *count > blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 62, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
#endif
        CMemory::Copy(buffer, blockmem + pos, *count);
        pos += *count;
    }
    return 0;
}

int CMemBlockStream::Read(unsigned __int64 count, char *buffer, unsigned int reportend) {
    if (count) {
#if RAD_IO_MEMBLOCKSTREAM_EMPTY_GUARD
        if (!blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 79, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
        if (pos + count > blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 82, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
#else
        if (pos + count > blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 79, RAD_SYM("RAD:CODE ERROR"), "Offset is past the end of the stream");
#endif
        CMemory::Copy(buffer, blockmem + pos, count);
        pos += count;
    }
    return 0;
}

int CMemBlockStream::Write(unsigned __int64 count, const char *buffer) {
    if (count) {
#if RAD_IO_MEMBLOCKSTREAM_EMPTY_GUARD
        if (!blocksize)
            return CErrMsg::CreateAndAddError(RAD_SRC, 101, RAD_SYM("RAD:CODE ERROR"), "Stream is empty");
#endif
        if (pos + count > blocksize) {
            unsigned __int64 newssize = blocksize * 2;
            while (pos + count > newssize)
                newssize *= 2;
            int erval = SetSize(newssize);
            if (erval)
                return erval;
        }
        CMemory::Copy(blockmem + pos, buffer, count);
        pos += count;
    }
    return 0;
}

void CMemBlockStream::SetMemBlock(CMemBlock &mb) {
    block = &mb;
    blockmem = block->GetString();
    blocksize = block->Size();
    pos = 0;
}

}
