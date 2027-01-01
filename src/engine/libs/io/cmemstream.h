#pragma once

#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine {
class CMemStream : public ::NRadEngine::CStream {
public:
    char *mem;
    unsigned __int64 sz;
    __int64 offset;
    unsigned int readonly;
    unsigned int padding;
    CMemStream() : mem(0), sz(0), offset(0), readonly(0)
    {
    }
    virtual int Close() {
        mem = nullptr;
        sz = 0;
        return 0;
    }
    virtual int Flush() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(EPosMode mode, __int64 pos) {
        if (mode == eFromStart)
            offset = pos;
        else if (mode == eFromCurrent)
            offset += pos;
        else
            offset = pos - 1 + sz;
        return 0;
    }
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
    virtual int Attach(char *&, __int64);
    void SetReadOnlyMemory(const char *, unsigned __int64);
    void SetReadWriteMemory(char *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CMemStream) == 48, "sizeof NRadEngine::CMemStream");
static_assert(offsetof(::NRadEngine::CMemStream, mem) == 16, "offsetof NRadEngine::CMemStream::mem");
static_assert(offsetof(::NRadEngine::CMemStream, sz) == 24, "offsetof NRadEngine::CMemStream::sz");
static_assert(offsetof(::NRadEngine::CMemStream, offset) == 32, "offsetof NRadEngine::CMemStream::offset");
static_assert(offsetof(::NRadEngine::CMemStream, readonly) == 40, "offsetof NRadEngine::CMemStream::readonly");
static_assert(offsetof(::NRadEngine::CMemStream, padding) == 44, "offsetof NRadEngine::CMemStream::padding");
namespace NRadEngine {
}

namespace NRadEngine {
inline void CMemStream::SetReadWriteMemory(char *buf, unsigned __int64 size) {
    readonly = 0;
    mem = buf;
    sz = size;
    offset = 0;
}
inline void CMemStream::SetReadOnlyMemory(const char *buf, unsigned __int64 size) {
    readonly = 1;
    mem = (char *)buf;
    sz = size;
    offset = 0;
}
}

namespace NRadEngine {
inline unsigned __int64 CMemStream::GetSize() const { return sz; }
inline unsigned __int64 CMemStream::GetPos() const { return offset; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline int CMemStream::Flush() const { return 0; }
}

namespace NRadEngine {
}
