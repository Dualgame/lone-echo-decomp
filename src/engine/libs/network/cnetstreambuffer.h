#pragma once

#include "engine/libs/containers/cheaparray.h"
#include <stddef.h>
namespace NRadEngine { class CNetStreamBuffer; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine {
class CNetStreamBuffer {
public:
    ::NRadEngine::CHeapArray<unsigned char,0> buffer;
    char *frontptr;
    unsigned __int64 used;
    CNetStreamBuffer();
    CNetStreamBuffer(const ::NRadEngine::CNetStreamBuffer &);
    CNetStreamBuffer(::NRadEngine::CNetStreamBuffer &&);
    ::NRadEngine::CNetStreamBuffer & operator=(const ::NRadEngine::CNetStreamBuffer &);
    ::NRadEngine::CNetStreamBuffer & operator=(::NRadEngine::CNetStreamBuffer &&);
    int Initialize(unsigned __int64, ::NRadEngine::CAllocator *);
    void Terminate();
    unsigned __int64 Used() const;
    unsigned __int64 Available() const;
    unsigned __int64 Size() const;
    unsigned __int64 ContiguousUsed() const;
    unsigned __int64 ContiguousAvailable() const;
    unsigned __int64 ContiguousSize() const;
    int Append(const char *, unsigned __int64);
    void Read(char *, unsigned __int64) const;
    char *Front();
    char *Back();
    void Free(unsigned __int64);
    void IncrementUsed(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CNetStreamBuffer) == 40, "sizeof NRadEngine::CNetStreamBuffer");
static_assert(offsetof(::NRadEngine::CNetStreamBuffer, buffer) == 0, "offsetof NRadEngine::CNetStreamBuffer::buffer");
static_assert(offsetof(::NRadEngine::CNetStreamBuffer, frontptr) == 24, "offsetof NRadEngine::CNetStreamBuffer::frontptr");
static_assert(offsetof(::NRadEngine::CNetStreamBuffer, used) == 32, "offsetof NRadEngine::CNetStreamBuffer::used");

namespace NRadEngine {
inline unsigned __int64 CNetStreamBuffer::ContiguousSize() const { return buffer.GetString() + buffer.Size() - frontptr; }
inline unsigned __int64 CNetStreamBuffer::ContiguousAvailable() const {
    const unsigned __int64 size = ContiguousSize();
    return used >= size ? buffer.Size() - used : size - used;
}
inline char *CNetStreamBuffer::Back() {
    const unsigned __int64 size = ContiguousSize();
    return used >= size ? (char *)buffer.Get() + (used - size) : frontptr + used;
}
}

namespace NRadEngine {
inline void CNetStreamBuffer::IncrementUsed(unsigned __int64 size) { used += size; }
}

inline char * NRadEngine::CNetStreamBuffer::Front() { return frontptr; }
inline unsigned __int64 NRadEngine::CNetStreamBuffer::Size() const { return buffer.Size(); }
inline unsigned __int64 NRadEngine::CNetStreamBuffer::Used() const { return used; }
