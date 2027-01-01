#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cpointer64.h"
#include "engine/libs/essentials/cstream.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
class CSerializer;
template <class T> class CStreamTable {
public:
    CPointer64<T> mem;
    unsigned int used;
    CFlagsT<unsigned int, 1> opts;
    enum { eDynamic = 1 };

protected:
    T *Item_(unsigned __int64 i) const { return mem + i; }

public:
    CStreamTable(unsigned int n) : mem(0), used(0), opts(0) { Reset(n); }
    CStreamTable(const CStreamTable &);
    CStreamTable &operator=(const CStreamTable &rhs) {
        if (this != &rhs) {
            Reset((unsigned int)rhs.Used());
            for (unsigned __int64 i = 0; i < used; ++i)
                (*this)[i] = rhs[i];
        }
        return *this;
    }
    ~CStreamTable() { Reset(0); }
    void Reset(unsigned int n);
    void ResetFrom(const CTable<T> &table);
    void ResetFrom(const CSimpleTable<T> &table);
    void AppendInto(CTable<T> &);
    void CopyInto(CTable<T> &);
    void CopyInto(CSimpleTable<T> &);
    void Attach(CPointer64<T>, unsigned int);
    void Detach();
    unsigned __int64 EntrySize() const { return sizeof(T); }
    unsigned __int64 Used() const { return used; }
    unsigned __int64 Last() const;
    unsigned __int64 Size() const;
    void Swap(CStreamTable &);
    void SwapEntries(unsigned __int64, unsigned __int64) const;
    T &operator[](unsigned __int64 i) const { RAD_ASSERT(i < used); RAD_ASSERT(Item_(i) != 0); return *Item_(i); }
    T *Get() const { return mem; }
    T *GetEntry(unsigned __int64) const;
    T &GetLast() const;
    unsigned __int64 GetIndex(const T *) const;
    void CopyEntry(unsigned __int64, T &) const;
    void SetEntry(unsigned __int64, const T &) const;
    void SetEntry(unsigned __int64, const T &, unsigned __int64) const;
    void SetEntry(unsigned __int64, const T *) const;
    void SetEntry(unsigned __int64 i, const T *entry, unsigned __int64 count) const {
        const unsigned __int64 end = CMath::Min(i + count, (unsigned __int64)used);
        for (; i < end; ++i)
            *Item_(i) = *entry;
    }
    void SetAllEntries(const T &) const;
    void SetAllEntries(const T *entry) const { SetEntry(0, entry, used); }
    void ZeroAll() const;
    int SerializeHeader(CSerializer &s) {
        unsigned __int64 ptr = 0;
        unsigned int pad = 0;
        if (s.SerializeMode() == CSerializer::eRead)
            Reset(0);
        RAD_RETURN_ON_ERROR(SerializeItem(s, ptr, RAD_SYM("ptr")));
        RAD_RETURN_ON_ERROR(SerializeItem(s, used, RAD_SYM("used")));
        RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
        return 0;
    }
    int SerializeData(CSerializer &s) {
        if (used) {
            if (s.SerializeMode() == CSerializer::eRead)
                Reset(used);
            T *memory = Get();
            RAD_RETURN_ON_ERROR(SerializeArray(s, used, memory));
        } else {
            mem = CPointer64<T>(0);
        }
        return 0;
    }
    int AttachToStream(CStream &s) {
        RAD_TRACE_SCOPE();
        if (used) {
            char *memory = 0;
            int erval = s.Attach(memory, used * sizeof(T));
            if (erval)
                return erval;
            mem = CPointer64<T>((T *)memory);
        }
        return 0;
    }
};

template <class T> void CStreamTable<T>::Reset(unsigned int n) {
    if (opts.True(eDynamic))
        CMemoryContext::Current().Free(mem);
    used = n;
    if (n) {
        mem = CPointer64<T>((T *)CMemoryContext::Current().Alloc(n * sizeof(T)));
        opts.SetFlags(eDynamic);
    } else {
        mem = CPointer64<T>(0);
        opts.SetFlags(0);
    }
}
template <class T> void CStreamTable<T>::ResetFrom(const CTable<T> &table) {
    Reset((unsigned int)table.Used());
    for (unsigned __int64 i = 0; i < used; ++i)
        (*this)[i] = table[i];
}
template <class T> void CStreamTable<T>::ResetFrom(const CSimpleTable<T> &table) {
    Reset((unsigned int)table.Used());
    for (unsigned __int64 i = 0; i < used; ++i)
        (*this)[i] = table[i];
}
static_assert(sizeof(CStreamTable<int>) == 16, "sizeof NRadEngine::CStreamTable<int>");
}

#include <stddef.h>
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine { class CPhGeoCluster; }
namespace NRadEngine { class CPhJointRef; }
namespace NRadEngine { class CPhParticle; }
namespace NRadEngine { class CPhTetra; }
namespace NRadEngine { class CPhTetraX; }
namespace NRadEngine { class CPhTetraXP; }
namespace NRadEngine { class CPhTriangle; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { struct SPhAttachPoint; }
namespace NRadEngine { struct SPhCtDistanceData; }
namespace NRadEngine { struct SPhRange; }
namespace NRadEngine { struct SPhSkinAnchor; }
namespace NRadEngine { struct SPhSphereTreeNode; }
namespace NRadEngine { struct SPhSubBody; }
