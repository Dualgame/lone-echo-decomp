#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include <string.h>
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "error/errormacros.h"
#include "essentials/utils.h"
#include "essentials/padding.h"
#include "engine/libs/essentials/inspectutils.h"

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

extern "C" void _ReadBarrier(void);
#pragma intrinsic(_ReadBarrier)

namespace NRadEngine {

class CSerializer;
class CMemBlock;

template <__int64 N> class CMemBlockA {
public:
    void *mem;
    unsigned __int64 size;
    CAllocator *allocator;
protected:
    void Constructor_(unsigned __int64 n) {
        RAD_ASSERT(N == 0 || (N & (N - 1)) == 0);
        Destructor_();
        size = n;
        if (size == 0)
            mem = (void *)-1;
        else if (N > 0)
            mem = allocator->AllocAligned(N, n);
        else
            mem = allocator->Alloc(n);
        RAD_ASSERT(mem != 0);
    }
    void Destructor_() {
        if (!IsValid() || size == 0)
            return;
        if (N > 0)
            allocator->FreeAligned(mem);
        else
            allocator->Free(mem);
        mem = 0;
        size = 0;
    }
public:
    CMemBlockA(unsigned __int64 sz = 0, CAllocator *a = CMemoryContext::CurrentPtr()) : mem(0), size(sz), allocator(a) {
        Constructor_(sz);
    }
    CMemBlockA(const CMemBlockA &rhs) : mem(0), size(rhs.size), allocator(rhs.allocator) {
        RAD_ASSERT(rhs.IsValid());
        allocator = rhs.allocator;
        Constructor_(rhs.size);
        if (IsValid()) {
            Copy(rhs);
            RAD_ASSERT_LOG(size == rhs.size);
        }
    }
    CMemBlockA(CMemBlockA &&rhs) : mem(rhs.mem), size(rhs.size), allocator(rhs.allocator) {
        rhs.mem = 0;
        rhs.size = 0;
    }
    ~CMemBlockA() { Destructor_(); }
    CMemBlockA &operator=(const CMemBlockA &rhs) {
        RAD_ASSERT(rhs.IsValid());
        if (size != rhs.size) {
            Destructor_();
            Constructor_(rhs.size);
        }
        if (IsValid()) {
            Copy(rhs);
            RAD_ASSERT_LOG(size == rhs.size);
        }
        return *this;
    }
    CMemBlockA &operator=(CMemBlockA &&rhs) {
        mem = rhs.mem;
        size = rhs.size;
        allocator = rhs.allocator;
        rhs.mem = 0;
        rhs.size = 0;
        return *this;
    }
    unsigned int IsMemEqual(const CMemBlockA &) const;
    unsigned int IsValid() const { return size == 0 || mem != 0; }
    void *Get() const { RAD_ASSERT(IsValid()); return mem; }
    char *GetString() const { RAD_ASSERT(IsValid()); return (char *)mem; }
    unsigned __int64 Size() const { return size; }
    void Set(unsigned char v) { CMemory::Fill(mem, v, size); }
    void Zero() { RAD_ASSERT(IsValid()); CMemory::Fill(mem, 0, size); }
    unsigned __int64 Copy(const CMemBlockA &rhs) {
        RAD_ASSERT(IsValid());
        RAD_ASSERT(rhs.IsValid());
        unsigned __int64 n = CMath::Min(size, rhs.size);
        if (n)
            CMemory::Copy(mem, rhs.mem, n);
        return n;
    }
    unsigned __int64 Copy(const CMemBlockA &, unsigned __int64);
    void Swap(CMemBlockA &o) {
        void *const m = mem;
        const unsigned __int64 s = size;
        CAllocator *const a = allocator;
        mem = o.mem;
        size = o.size;
        allocator = o.allocator;
        o.mem = m;
        o.size = s;
        o.allocator = a;
    }
    void Transfer(CMemBlockA &rhs) {
        Destructor_();
        mem = rhs.mem;
        size = rhs.size;
        allocator = rhs.allocator;
        rhs.Detach();
    }
    void Resize(unsigned __int64 newsize, unsigned int keep) {
        if (newsize != size) {
            if (N > 0) {
                void *newmem = 0;
                if (newsize > 0)
                    newmem = allocator->AllocAligned(N, newsize);
                else
                    newmem = (void *)-1;
                RAD_ASSERT(newmem != 0);
                if (size > 0) {
                    if (newsize > 0 && keep) {
                        CMemory::Copy(newmem, mem, size < newsize ? size : newsize);
                    }
                    allocator->FreeAligned(mem);
                }
                if (newsize > size)
                    CMemory::Fill((char *)newmem + size, 0, newsize - size);
                mem = newmem;
            } else {
                void *actualmem = size > 0 ? mem : 0;
                mem = allocator->ReAlloc(actualmem, newsize);
                RAD_ASSERT(newsize == 0 || mem != 0);
                if (newsize == 0)
                    mem = (void *)-1;
                else if (newsize > size)
                    CMemory::Fill((char *)mem + size, 0, newsize - size);
            }
            RAD_ASSERT((newsize == 0) || (mem != 0));
            size = newsize;
        }
    }
    void Fill(unsigned char, unsigned __int64, unsigned __int64);
    int ReadFromStream(CStream &);
    int WriteToStream(CStream &) const;
    int AttachToStream(CStream &stream) {
        unsigned int tsize;
        RAD_RETURN_ON_ERROR(stream.Read(sizeof(tsize), (char *)&tsize, 1));
        const unsigned __int64 padding = DeterminePadding<N>(sizeof(tsize));
        if (padding)
            RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromCurrent, padding));
        size = tsize;
        if (tsize == 0)
            return 0;
        char *attachmem = 0;
        RAD_RETURN_ON_ERROR(stream.Attach(attachmem, tsize));
        RAD_ASSERT(N == 0 || isaligned<unsigned __int64>((unsigned __int64)attachmem, N));
        mem = attachmem;
        return 0;
    }
    int Serialize(CSerializer &);
    void Detach() {
        RAD_ASSERT(IsValid());
        mem = 0;
        size = 0;
    }
    void Attach(void *m, unsigned __int64 n, CAllocator *a = 0) {
        RAD_ASSERT((n == 0) || (m != 0));
        RAD_ASSERT(N == 0 || isaligned<unsigned __int64>((unsigned __int64)m, N));
        mem = m;
        size = n;
        allocator = a ? a : CMemoryContext::ContextUnsafe() ? &CMemoryContext::Current() : nullptr;
    }
    void Attach_(void *m) { mem = m; }
    void Set_(void *m, unsigned __int64 n, CAllocator *a) {
        mem = m;
        size = n;
        allocator = a;
    }
    void SetSize_(unsigned __int64 n) { size = n; }
    CAllocator *Allocator() const { return allocator; }
    void SetAllocator(CAllocator &a) { RAD_ASSERT(size == 0); allocator = &a; }
};

template <class T, __int64 N> class CMemBlockTA : public CMemBlockA<N> {
public:
    CMemBlockTA(unsigned __int64 n, CAllocator *a) : CMemBlockA<N>(n * sizeof(T), a) {}
    T &operator[](unsigned __int64 i) const { return ((T *)this->mem)[i]; }
    T *Get() const { return (T *)CMemBlockA<N>::Get(); }
    void Resize(unsigned __int64 n, unsigned int keep) { CMemBlockA<N>::Resize(n * sizeof(T), keep); }
};

template <__int64 N> class CMemBlockAttachA : public CMemBlockA<N> {
public:
    CFlagsT<unsigned int, 1> flags;
    SPad<4> padding;
    CMemBlockAttachA(unsigned __int64 n, CAllocator *a) : CMemBlockA<N>(n, a), flags(0), padding(0) {}
    ~CMemBlockAttachA() {
        if (flags.True(1)) {
            this->CMemBlockA<N>::Detach();
            flags.Clear(1);
        }
    }
    void Detach();
    int AttachToStream(CStream &);
};

template <__int64 N> int CMemBlockAttachA<N>::AttachToStream(CStream &s) {
    flags.Set(1);
    return CMemBlockA<N>::AttachToStream(s);
}

class CMemBlockAttach : public CMemBlockAttachA<0> {
public:
    CMemBlockAttach(unsigned __int64 n = 0, CAllocator *a = CMemoryContext::CurrentPtr()) : CMemBlockAttachA<0>(n, a) {}
};
static_assert(sizeof(::NRadEngine::CMemBlockAttach) == 32, "sizeof NRadEngine::CMemBlockAttach");

template <__int64 N> int CMemBlockA<N>::Serialize(CSerializer &serializer) {
    unsigned int tused = (unsigned int)Size();
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, tused, RAD_SYM("tused")));
    const unsigned __int64 padding = DeterminePadding<N>(sizeof(tused));
    if (padding > 0)
        RAD_RETURN_ON_ERROR(serializer.SerializePad(padding));
    if (serializer.SerializeMode() == CSerializer::eRead)
        Resize(tused, 1);
    else if (serializer.SerializeMode() == CSerializer::eAttach)
        Destructor_();
    if (tused == 0)
        return 0;
    if (serializer.SerializeMode() == CSerializer::eAttach) {
        char *data = 0;
        RAD_RETURN_ON_ERROR(SerializeArray(serializer, tused, data));
        Attach(data, tused, allocator);
        return 0;
    }
    char *data = GetString();
    return SerializeArray(serializer, tused, data);
}

}
namespace NRadEngine {
class CMemBlock : public CMemBlockA<0> {
public:
    CMemBlock(unsigned __int64 = 0, CAllocator * = CMemoryContext::CurrentPtr());
    template <class I> int Inspect(I &inspector);
};
static_assert(sizeof(::NRadEngine::CMemBlock) == 24, "sizeof NRadEngine::CMemBlock");
static_assert(sizeof(CMemBlock) == 24, "sizeof CMemBlock");
inline CMemBlock::CMemBlock(unsigned __int64 n, CAllocator *a) : CMemBlockA<0>(n, a) {}
template <class I> int CMemBlock::Inspect(I &inspector) {
    RAD_INSPECT(mem);
    RAD_INSPECT(size);
    RAD_INSPECT(allocator);
    return 0;
}
}
