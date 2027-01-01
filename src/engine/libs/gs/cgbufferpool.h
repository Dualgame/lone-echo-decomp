#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGBufferPool; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CGBufferedMemHandle; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine {
class CGBufferedMemHandle {
public:
    friend class CGBufferPool;
    ::NRadEngine::CGBufferPool * parent;
    unsigned __int64 firstelement;
    unsigned __int64 numelements;
    ::NRadEngine::SGBufferInput bufferinput;
private:
    CGBufferedMemHandle(::NRadEngine::CGBufferPool *, unsigned __int64, unsigned __int64);
public:
    ~CGBufferedMemHandle();
    void FillData(const void *, unsigned __int64);
    ::NRadEngine::SGBufferInput * Input();
    void *LockedMemory();
    unsigned int IsLocked() const;
    unsigned __int64 FirstElement() const;
    unsigned __int64 NumElements() const;
    unsigned __int64 Stride() const;
    unsigned __int64 Size() const;
};
}
static_assert(sizeof(::NRadEngine::CGBufferedMemHandle) == 32, "sizeof NRadEngine::CGBufferedMemHandle");
static_assert(offsetof(::NRadEngine::CGBufferedMemHandle, parent) == 0, "offsetof NRadEngine::CGBufferedMemHandle::parent");
static_assert(offsetof(::NRadEngine::CGBufferedMemHandle, firstelement) == 8, "offsetof NRadEngine::CGBufferedMemHandle::firstelement");
static_assert(offsetof(::NRadEngine::CGBufferedMemHandle, numelements) == 16, "offsetof NRadEngine::CGBufferedMemHandle::numelements");
static_assert(offsetof(::NRadEngine::CGBufferedMemHandle, bufferinput) == 24, "offsetof NRadEngine::CGBufferedMemHandle::bufferinput");
namespace NRadEngine {
class CGBufferPool {
public:
    struct SMemRecord {
        unsigned int operator<(const ::NRadEngine::CGBufferPool::SMemRecord &) const;
        unsigned int operator>(const ::NRadEngine::CGBufferPool::SMemRecord &) const;
        unsigned __int64 firstelement;
        unsigned __int64 numelements;
    };
    ::NRadEngine::CGBuffer gpumem;
    ::NRadEngine::CTable<::NRadEngine::CGBufferedMemHandle *> handles;
    ::NRadEngine::CTable<::NRadEngine::CGBufferPool::SMemRecord> freememory;
    void *lockedmem;
    unsigned __int64 elementstride;
    unsigned __int64 totalelements;
    unsigned __int64 totalused;
private:
    unsigned int FindFreeMemory(::NRadEngine::CGBufferPool::SMemRecord &);
    void RequestResizeAndAdd(unsigned __int64, ::NRadEngine::CGBufferPool::SMemRecord &);
    void Defragment();
public:
    CGBufferPool() : gpumem(), handles(), freememory(), lockedmem(nullptr), elementstride(0), totalelements(0), totalused(0) {}
    void Initialize(unsigned __int64, unsigned __int64, const char *);
    void Shutdown();
    ::NRadEngine::CGBufferedMemHandle * RequestMemory(unsigned __int64);
    void ReleaseMemory(::NRadEngine::CGBufferedMemHandle *);
    void *Lock();
    void Unlock();
    void *LockedMemory();
    unsigned int IsLocked() const;
    const ::NRadEngine::CGBuffer & Buffer() const;
    unsigned __int64 ElementStride() const;
    unsigned __int64 TotalElements() const;
    unsigned __int64 TotalUsed() const;
};
}
static_assert(sizeof(::NRadEngine::CGBufferPool) == 192, "sizeof NRadEngine::CGBufferPool");
static_assert(offsetof(::NRadEngine::CGBufferPool, gpumem) == 0, "offsetof NRadEngine::CGBufferPool::gpumem");
static_assert(offsetof(::NRadEngine::CGBufferPool, handles) == 48, "offsetof NRadEngine::CGBufferPool::handles");
static_assert(offsetof(::NRadEngine::CGBufferPool, freememory) == 104, "offsetof NRadEngine::CGBufferPool::freememory");
static_assert(offsetof(::NRadEngine::CGBufferPool, lockedmem) == 160, "offsetof NRadEngine::CGBufferPool::lockedmem");
static_assert(offsetof(::NRadEngine::CGBufferPool, elementstride) == 168, "offsetof NRadEngine::CGBufferPool::elementstride");
static_assert(offsetof(::NRadEngine::CGBufferPool, totalelements) == 176, "offsetof NRadEngine::CGBufferPool::totalelements");
static_assert(offsetof(::NRadEngine::CGBufferPool, totalused) == 184, "offsetof NRadEngine::CGBufferPool::totalused");
static_assert(sizeof(::NRadEngine::CGBufferPool::SMemRecord) == 16, "sizeof NRadEngine::CGBufferPool::SMemRecord");
static_assert(offsetof(::NRadEngine::CGBufferPool::SMemRecord, firstelement) == 0, "offsetof NRadEngine::CGBufferPool::SMemRecord::firstelement");
static_assert(offsetof(::NRadEngine::CGBufferPool::SMemRecord, numelements) == 8, "offsetof NRadEngine::CGBufferPool::SMemRecord::numelements");

inline const NRadEngine::CGBuffer &NRadEngine::CGBufferPool::Buffer() const { return gpumem; }
namespace NRadEngine {
inline unsigned __int64 CGBufferPool::ElementStride() const { return elementstride; }
inline unsigned __int64 CGBufferedMemHandle::Stride() const { return parent->ElementStride(); }
inline unsigned __int64 CGBufferedMemHandle::Size() const { return NumElements() * Stride(); }
}

namespace NRadEngine {
}

inline unsigned __int64 NRadEngine::CGBufferedMemHandle::FirstElement() const { return firstelement; }
inline ::NRadEngine::SGBufferInput * NRadEngine::CGBufferedMemHandle::Input() { return &bufferinput; }
inline unsigned __int64 NRadEngine::CGBufferedMemHandle::NumElements() const { return numelements; }
