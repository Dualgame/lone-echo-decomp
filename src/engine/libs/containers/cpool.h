#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CPoolBase; }
namespace NRadEngine { class CPoolBufferBase; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSpinLock; }
namespace NRadEngine {
class CPoolBufferBase {
    template <class, __int64, __int64> friend class CPool;
public:
    ::NRadEngine::CPoolBase * pool;
    ::NRadEngine::CPoolBufferBase * next;
protected:
    virtual unsigned int ConstructElements() const = 0;
    virtual void Setup(const ::NRadEngine::CMemParmsT<unsigned __int64> &) = 0;
    virtual void Shutdown() = 0;
    virtual void SetAllocator(::NRadEngine::CAllocator &) = 0;
    virtual void SetExpansion(unsigned int) = 0;
    virtual void SetMaxUsed(unsigned int) = 0;
    virtual void Reserve(unsigned int) = 0;
    virtual void Grow(unsigned int) = 0;
    virtual void RemoveAll() = 0;
    virtual void Construct(unsigned __int64) = 0;
    virtual void Destruct(unsigned __int64) = 0;
    virtual unsigned __int64 MemSize() const = 0;
    virtual int WriteToStream(::NRadEngine::CStream &) const = 0;
    virtual int ReadFromStream(::NRadEngine::CStream &) = 0;
public:
    CPoolBufferBase();
    virtual ~CPoolBufferBase();
    void Attach(::NRadEngine::CPoolBase &);
    void Detach();
    ::NRadEngine::CSpinLock * Lock() const;
    unsigned int Iterate(unsigned int) const;
    unsigned int InUse(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::CPoolBufferBase) == 24, "sizeof NRadEngine::CPoolBufferBase");
static_assert(offsetof(::NRadEngine::CPoolBufferBase, pool) == 8, "offsetof NRadEngine::CPoolBufferBase::pool");
static_assert(offsetof(::NRadEngine::CPoolBufferBase, next) == 16, "offsetof NRadEngine::CPoolBufferBase::next");
namespace NRadEngine {
class CPoolBase {
    friend class CPoolBufferBase;
public:
    mutable ::NRadEngine::CSpinLockPtr lock;
protected:
    virtual void AddBuffer(::NRadEngine::CPoolBufferBase &) = 0;
    virtual void RemoveBuffer(::NRadEngine::CPoolBufferBase &) = 0;
public:
    ::NRadEngine::CSpinLock & Lock() const;
    virtual unsigned int Iterate(unsigned int) const = 0;
    virtual unsigned int InUse(unsigned int) const = 0;
};
}
static_assert(sizeof(::NRadEngine::CPoolBase) == 24, "sizeof NRadEngine::CPoolBase");
static_assert(offsetof(::NRadEngine::CPoolBase, lock) == 8, "offsetof NRadEngine::CPoolBase::lock");
namespace NRadEngine {
inline CPoolBufferBase::~CPoolBufferBase() {}
}

#include <atomic>
#include <new>
#include <utility>
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "threading/cspinlocker.h"
#include "threading/cspinlockptr.h"
#include "containers/cmempool.h"
#include "containers/chashtable.h"
#include "essentials/padding.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
template <class T0> class CMemPoolT : public CMemPoolA<sizeof(T0), __alignof(T0)> {
public:
    T0 *Alloc() { return (T0 *)CMemPoolA<sizeof(T0), __alignof(T0)>::Alloc(); }
    void Free(T0 *);
    void Delete(T0 *);
    T0 &operator[](unsigned __int64 i) {
        unsigned __int64 blocki = i / this->blockcapacity;
        unsigned __int64 locali = i % this->blockcapacity;
        char *entries = (char *)this->Block(blocki)->Entries();
        return *(T0 *)(entries + this->EntrySize() * locali);
    }
    const T0 &operator[](unsigned __int64 i) const {
        unsigned __int64 blocki = i / this->blockcapacity;
        unsigned __int64 locali = i % this->blockcapacity;
        const char *entries = (const char *)this->Block(blocki)->Entries();
        return *(const T0 *)(entries + this->EntrySize() * locali);
    }
    unsigned __int64 Used() const { return this->nblocks > 0 ? (this->nblocks - 1) * this->blockcapacity + this->blockused : 0; }
    unsigned __int64 Last() const { return Used() - 1; }
    using CMemPoolA<sizeof(T0), __alignof(T0)>::CMemPoolA;
};
template <class T0, __int64 N1, __int64 N2> class CPool : public CPoolBase {
public:
    struct alignas(N2) SEntry {
        unsigned int next;
        unsigned int prev;
        T0 payload;
    };
    CMemPoolT<SEntry> data;
    CPoolBufferBase *buffers;
    unsigned int freelist;
    unsigned int usedlist;
    unsigned int usedlistend;
    std::atomic<unsigned int> curused;
    unsigned int maxused;
    SPad<4> pad0;
protected:
    virtual void AddBuffer(CPoolBufferBase &buf) {
        if (buf.pool != this) {
            buf.Detach();
            CSpinLocker _l(lock, 0, 1);
            buf.pool = this;
            buf.Setup(CMemParmsT<unsigned __int64>(maxused, data.BlockCapacity(), data.Allocator()));
            buf.Grow((unsigned int)data.Used());
            CPoolBufferBase **it = &buffers;
            while (*it)
                it = &(*it)->next;
            *it = &buf;
        }
    }
    virtual void RemoveBuffer(CPoolBufferBase &buf) {
        CSpinLocker _l(lock, 0, 1);
        CPoolBufferBase **it = &buffers;
        while (*it != &buf)
            it = &(*it)->next;
        *it = (*it)->next;
        buf.next = 0;
        if (buf.ConstructElements()) {
            for (unsigned int idx = usedlistend; idx != (unsigned int)-1; idx = data[idx].prev)
                buf.Destruct(idx);
        }
        buf.Shutdown();
        buf.pool = 0;
    }
public:
    CPool(unsigned int prealloc, unsigned int maxused)
        : buffers(0), freelist((unsigned int)-1), usedlist((unsigned int)-1), usedlistend((unsigned int)-1), curused(0), maxused(maxused), pad0(0) {
        if (maxused > 0) {
            data.InitializeWithBlockCapacity(maxused, CMemoryContext::Current());
            data.ReserveBlocks(1);
        } else if (prealloc > 0) {
            data.InitializeWithBlockCapacity(prealloc, CMemoryContext::Current());
        } else if (CMemoryContext::CurrentPtr()) {
            data.InitializeWithBlockSize(0, CMemoryContext::Current());
        }
    }
    ~CPool() {
        for (unsigned int idx = usedlistend; idx != (unsigned int)-1; idx = data[idx].prev) {
            if (N1)
                CMemory::Destruct(&data[idx].payload);
            for (CPoolBufferBase *it = buffers; it; it = it->next)
                it->Destruct(idx);
        }
        usedlist = (unsigned int)-1;
        usedlistend = (unsigned int)-1;
        while (CPoolBufferBase *it = buffers)
            RemoveBuffer(*it);
    }
    template <class... Args> unsigned int Add(Args &&... args) {
        CSpinLocker _l(lock, 0, 1);
        if (Full())
            return (unsigned int)-1;
        unsigned int outindex;
        SEntry *entry;
        if (freelist != (unsigned int)-1) {
            outindex = freelist;
            freelist = data[freelist].next;
            if (freelist != (unsigned int)-1)
                data[freelist].prev = (unsigned int)-1;
            entry = &data[outindex];
            new (&entry->payload) T0(std::forward<Args>(args)...);
            for (CPoolBufferBase *it = buffers; it; it = it->next)
                it->Construct(outindex);
        } else {
            entry = data.Alloc();
            if (!entry)
                return (unsigned int)-1;
            new (&entry->payload) T0(std::forward<Args>(args)...);
            for (CPoolBufferBase *it = buffers; it; it = it->next)
                it->Grow(1);
            outindex = (unsigned int)data.Last();
        }
        curused += 1;
        entry->prev = (unsigned int)-1;
        entry->next = usedlist;
        if (usedlist != (unsigned int)-1)
            data[usedlist].prev = outindex;
        else
            usedlistend = outindex;
        usedlist = outindex;
        return outindex;
    }
    virtual unsigned int Iterate(unsigned int idx) const { return idx != (unsigned int)-1 ? data[idx].prev : usedlistend; }
    unsigned int Remove(unsigned int idx) {
        CSpinLocker _l(lock, 0, 1);
        if (!InUse(idx))
            return (unsigned int)-1;
        SEntry &entry = data[idx];
        const unsigned int prev = entry.prev;
        const unsigned int next = entry.next;
        if (N1)
            CMemory::Destruct(&entry.payload);
        for (CPoolBufferBase *it = buffers; it; it = it->next)
            it->Destruct(idx);
        if (prev != (unsigned int)-1)
            data[prev].next = next;
        else
            usedlist = next;
        if (next != (unsigned int)-1)
            data[next].prev = prev;
        else
            usedlistend = prev;
        entry.next = freelist;
        entry.prev = (unsigned int)-1;
        freelist = idx;
        curused -= 1;
        return prev;
    }
    virtual unsigned int InUse(unsigned int idx) const {
        return idx < data.Used() && (idx == usedlist || data[idx].prev != (unsigned int)-1);
    }
    T0 &Get(unsigned int idx) { RAD_ASSERT(InUse(idx)); return data[idx].payload; }
    const T0 &Get(unsigned int idx) const { RAD_ASSERT(InUse(idx)); return data[idx].payload; }
    T0 *Resolve(unsigned int);
    const T0 *Resolve(unsigned int) const;
    unsigned int Used() const { return curused; }
    unsigned int Empty() const;
    unsigned int Full() const { return maxused > 0 && curused >= maxused; }
    unsigned __int64 MemSize() const;
    void RemoveAll() {
        CSpinLocker _l(lock, 0, 1);
        for (unsigned int idx = usedlistend; idx != (unsigned int)-1; idx = data[idx].prev) {
            if (N1)
                CMemory::Destruct(&data[idx].payload);
            for (CPoolBufferBase *it = buffers; it; it = it->next)
                it->Destruct(idx);
        }
        freelist = (unsigned int)-1;
        usedlist = (unsigned int)-1;
        usedlistend = (unsigned int)-1;
        data.Reset();
        for (CPoolBufferBase *it = buffers; it; it = it->next)
            it->RemoveAll();
        curused = 0;
    }
    void SetAllocator(CAllocator &);
    void SetExpansion(unsigned int);
    void SetMaxUsed(unsigned int);
    void Reserve(unsigned int);
    int WriteToStream(CStream &) const;
    int ReadFromStream(CStream &);
};
template <class T0, __int64 N1> class CPoolBuffer : public CPoolBufferBase {
public:
    CMemPoolT<T0> data;
    SPaddedVar<T0,8,void> defval;
protected:
    virtual unsigned int ConstructElements() const;
    virtual void Setup(const CMemParmsT<unsigned __int64> &);
    virtual void Shutdown();
    virtual void SetAllocator(CAllocator &);
    virtual void SetExpansion(unsigned int);
    virtual void SetMaxUsed(unsigned int);
    virtual void Reserve(unsigned int);
    virtual void Grow(unsigned int);
    virtual void RemoveAll();
    virtual void Construct(unsigned __int64);
    virtual void Destruct(unsigned __int64);
    virtual unsigned __int64 MemSize() const;
    virtual int WriteToStream(CStream &) const;
    virtual int ReadFromStream(CStream &);
public:
    CPoolBuffer(const T0 &);
    virtual ~CPoolBuffer();
    T0 &Get(unsigned int);
    const T0 &Get(unsigned int) const;
    T0 *Resolve(unsigned int);
    const T0 *Resolve(unsigned int) const;
};
}

namespace NRadEngine {
template <class T0, __int64 N1, __int64 N2> inline unsigned int CPool<T0, N1, N2>::Empty() const { return curused == 0; }
}

namespace NRadEngine {
inline void CPoolBufferBase::Attach(CPoolBase &p) { p.AddBuffer(*this); }
inline void CPoolBufferBase::Detach() {
    if (pool)
        pool->RemoveBuffer(*this);
}
}

namespace NRadEngine {
template <class T0, __int64 N1> inline CPoolBuffer<T0, N1>::CPoolBuffer(const T0 &def) : defval(def) {}
template <class T0, __int64 N1> inline CPoolBuffer<T0, N1>::~CPoolBuffer() { Detach(); }
template <class T0, __int64 N1> inline T0 &CPoolBuffer<T0, N1>::Get(unsigned int idx) { RAD_ASSERT(pool); RAD_ASSERT(pool->InUse(idx)); return data[idx]; }
template <class T0, __int64 N1> inline const T0 &CPoolBuffer<T0, N1>::Get(unsigned int idx) const { RAD_ASSERT(pool); RAD_ASSERT(pool->InUse(idx)); return data[idx]; }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline unsigned int CPoolBufferBase::Iterate(unsigned int idx) const { return pool ? pool->Iterate(idx) : (unsigned int)-1; }
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Setup(const CMemParmsT<unsigned __int64> &parms) {
    if (parms.Prealloc() > 0) {
        data.InitializeWithBlockCapacity(parms.Prealloc(), *parms.Allocator());
        data.ReserveBlocks(1);
    } else if (parms.ExpandF() > 0) {
        data.InitializeWithBlockCapacity(parms.ExpandF(), *parms.Allocator());
    } else if (parms.Allocator()) {
        data.InitializeWithBlockSize(0, *parms.Allocator());
    }
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Shutdown() { data.Shutdown(); }
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Grow(unsigned int count) {
    for (unsigned int i = 0; i < count; ++i) {
        T0 *entry = data.Alloc();
        RAD_ASSERT(entry != nullptr);
        if (entry)
            new (entry) T0(defval);
    }
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::SetAllocator(CAllocator &allocator) {
    RAD_ASSERT(data.Used() == 0);
    data.InitializeWithBlockSize(data.BlockSize(), allocator);
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::SetExpansion(unsigned int expandf) {
    RAD_ASSERT(data.Used() == 0);
    data.InitializeWithBlockCapacity(expandf, *data.Allocator());
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::SetMaxUsed(unsigned int maxused) {
    if (maxused > 0) {
        RAD_ASSERT(data.Used() == 0);
        data.InitializeWithBlockCapacity(maxused, *data.Allocator());
        data.ReserveBlocks(1);
    }
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Reserve(unsigned int count) { data.ReserveEntries(count); }
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::RemoveAll() { data.Reset(); }
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Construct(unsigned __int64 idx) {
    if (N1)
        CMemory::Construct<T0>(&data[idx]);
}
template <class T0, __int64 N1> inline void CPoolBuffer<T0, N1>::Destruct(unsigned __int64 idx) {
    if (N1)
        CMemory::Destruct(&data[idx]);
}
template <class T0, __int64 N1> inline unsigned __int64 CPoolBuffer<T0, N1>::MemSize() const { return data.Size(); }
template <class T0, __int64 N1> inline int CPoolBuffer<T0, N1>::WriteToStream(CStream &stream) const {
    for (unsigned int idx = Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = Iterate(idx))
        RAD_RETURN_ON_ERROR(stream.Write(data[idx]));
    return 0;
}
template <class T0, __int64 N1> inline int CPoolBuffer<T0, N1>::ReadFromStream(CStream &stream) {
    for (unsigned int idx = Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = Iterate(idx))
        RAD_RETURN_ON_ERROR(stream.Read(data[idx]));
    return 0;
}
template <class T0, __int64 N1, __int64 N2> inline void CPool<T0, N1, N2>::SetMaxUsed(unsigned int amaxused) {
    maxused = amaxused;
    if (amaxused > 0) {
        RAD_ASSERT(data.Used() == 0);
        data.InitializeWithBlockCapacity(amaxused, *data.Allocator());
        data.ReserveBlocks(1);
    }
    for (CPoolBufferBase *it = buffers; it; it = it->next)
        it->SetMaxUsed(amaxused);
}
template <class T0, __int64 N1, __int64 N2> inline void CPool<T0, N1, N2>::Reserve(unsigned int count) {
    if (maxused == 0) {
        CSpinLocker _l(lock, 0, 1);
        data.ReserveEntries(count);
        for (CPoolBufferBase *it = buffers; it; it = it->next)
            it->Reserve(count);
    }
}
template <class T0, __int64 N1, __int64 N2> inline int CPool<T0, N1, N2>::WriteToStream(CStream &stream) const {
    CSpinLocker _l(lock, 0, 1);
    RAD_RETURN_ON_ERROR(stream.Write(maxused));
    RAD_RETURN_ON_ERROR(stream.Write(curused));
    for (unsigned int idx = Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = Iterate(idx))
        RAD_RETURN_ON_ERROR(stream.Write(data[idx].payload));
    for (const CPoolBufferBase *it = buffers; it; it = it->next)
        RAD_RETURN_ON_ERROR(it->WriteToStream(stream));
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1, __int64 N2> inline int CPool<T0, N1, N2>::ReadFromStream(CStream &stream) {
    RemoveAll();
    usedlist = (unsigned int)-1;
    RAD_RETURN_ON_ERROR(stream.Read(maxused));
    RAD_RETURN_ON_ERROR(stream.Read(curused));
    if (maxused > 0 && curused > maxused)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\containers/cpool.h", 858, RAD_SYM("RAD:CODE ERROR"), "CPool::ReadFromStream: curused exceeds maxused");
    unsigned int idx;
    for (idx = 0; idx < curused; ++idx) {
        SEntry *entry = data.Alloc();
        if (!entry)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\containers/cpool.h", 864, RAD_SYM("RAD:CODE ERROR"), "CPool::ReadFromStream: out of memory");
        entry->prev = (unsigned int)-1;
        entry->next = usedlist;
        if (usedlist != (unsigned int)-1)
            data[usedlist].prev = idx;
        else
            usedlistend = idx;
        usedlist = idx;
        if (N1)
            new (&entry->payload) T0();
        RAD_RETURN_ON_ERROR(stream.Read(entry->payload));
    }
    for (CPoolBufferBase *it = buffers; it; it = it->next) {
        it->Grow(idx);
        RAD_RETURN_ON_ERROR(it->ReadFromStream(stream));
    }
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1> unsigned int CPoolBuffer<T0, N1>::ConstructElements() const { return 0; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPoolBufferBase::CPoolBufferBase() : pool(nullptr), next(nullptr) {}
