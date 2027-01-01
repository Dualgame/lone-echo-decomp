#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/network/cnetstreambuffer.h"
#include <stddef.h>
namespace NRadEngine { class CNetStreamDefragmenter; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine {
class CNetStreamDefragmenter {
public:
    ::NRadEngine::CDelegate<int,char*,unsigned __int64&> recvfn;
    unsigned __int64 recvlen;
    ::NRadEngine::CNetStreamBuffer buffer;
    CNetStreamDefragmenter();
    CNetStreamDefragmenter(const ::NRadEngine::CNetStreamDefragmenter &);
    CNetStreamDefragmenter(::NRadEngine::CNetStreamDefragmenter &&);
    ::NRadEngine::CNetStreamDefragmenter & operator=(const ::NRadEngine::CNetStreamDefragmenter &);
    ::NRadEngine::CNetStreamDefragmenter & operator=(::NRadEngine::CNetStreamDefragmenter &&);
    int Initialize(unsigned __int64, ::NRadEngine::CAllocator *);
    void Terminate();
    unsigned __int64 Capacity() const;
    void QueueReceive(const ::NRadEngine::CDelegate<int,char*,unsigned __int64&> &, unsigned __int64);
    char *DefragmentAlloc(unsigned __int64 &);
    int DefragmentCommit(unsigned __int64);
    int DefragmentExternal(const ::NRadEngine::CArrayView<unsigned char,0> &);
};
}
static_assert(sizeof(::NRadEngine::CNetStreamDefragmenter) == 80, "sizeof NRadEngine::CNetStreamDefragmenter");
static_assert(offsetof(::NRadEngine::CNetStreamDefragmenter, recvfn) == 0, "offsetof NRadEngine::CNetStreamDefragmenter::recvfn");
static_assert(offsetof(::NRadEngine::CNetStreamDefragmenter, recvlen) == 32, "offsetof NRadEngine::CNetStreamDefragmenter::recvlen");
static_assert(offsetof(::NRadEngine::CNetStreamDefragmenter, buffer) == 40, "offsetof NRadEngine::CNetStreamDefragmenter::buffer");

namespace NRadEngine {
inline int CNetStreamDefragmenter::Initialize(unsigned __int64 size, CAllocator *allocator) { return buffer.Initialize(size, allocator); }
inline void CNetStreamDefragmenter::QueueReceive(const CDelegate<int, char *, unsigned __int64 &> &fn, unsigned __int64 len) {
    recvfn = fn;
    recvlen = len;
}
}

namespace NRadEngine {
inline char *CNetStreamDefragmenter::DefragmentAlloc(unsigned __int64 &size) {
    RAD_ASSERT(defragmentpending == false);
    size = buffer.ContiguousAvailable();
    return buffer.Back();
}
}

inline unsigned __int64 NRadEngine::CNetStreamDefragmenter::Capacity() const { return buffer.Size(); }
