#pragma once

#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine {
class CComputeSizeStream : public ::NRadEngine::CStream {
public:
    unsigned __int64 size;
    unsigned __int64 maxsize;
    unsigned __int64 pos;
    CComputeSizeStream();
    unsigned __int64 Size() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Position() const;
    virtual int Close();
    virtual int Flush() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64 totalsize) {
        size = totalsize;
        if (pos > totalsize)
            pos = totalsize;
        if (totalsize > maxsize)
            maxsize = totalsize;
        return 0;
    }
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(::NRadEngine::CStream::EPosMode, __int64);
    virtual int Attach(char *&, __int64);
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
};
}
static_assert(sizeof(::NRadEngine::CComputeSizeStream) == 40, "sizeof NRadEngine::CComputeSizeStream");
static_assert(offsetof(::NRadEngine::CComputeSizeStream, size) == 16, "offsetof NRadEngine::CComputeSizeStream::size");
static_assert(offsetof(::NRadEngine::CComputeSizeStream, maxsize) == 24, "offsetof NRadEngine::CComputeSizeStream::maxsize");
static_assert(offsetof(::NRadEngine::CComputeSizeStream, pos) == 32, "offsetof NRadEngine::CComputeSizeStream::pos");

namespace NRadEngine {
inline unsigned __int64 CComputeSizeStream::GetSize() const { return size; }
}

namespace NRadEngine {
inline int CComputeSizeStream::Close() { return 0; }
inline int CComputeSizeStream::Flush() const { return 0; }
}

namespace NRadEngine {
inline unsigned __int64 CComputeSizeStream::GetPos() const { return pos; }
}

namespace NRadEngine {
}

inline NRadEngine::CComputeSizeStream::CComputeSizeStream() : size(0), maxsize(0), pos(0) {}

inline unsigned __int64 NRadEngine::CComputeSizeStream::Size() const { return size; }
