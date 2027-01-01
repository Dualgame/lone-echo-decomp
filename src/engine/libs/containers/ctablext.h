#pragma once
#include "containers/ctable.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"

namespace NRadEngine {

template <class T> class CTableXT : public CTable<T> {
public:
    CTableXT(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>());
    CTableXT(const CTableXT &table);
    ~CTableXT();
    void SetExternalReadOnly(const void *newmem, unsigned __int64 count);
    using CTable<T>::Append;
    CTableXT &operator=(const CTableXT &table);
    using CTable<T>::Setup;
    void Setup(const CMemParmsT<unsigned __int64> &parms, unsigned __int64 used);
    void Transfer(CTableXT &rhs);
    using CTable<T>::GrowAll;
    void Grow();
    void Grow(const T &entry);
    void Grow(const T *entry);
    void Grow(const T &entry, unsigned __int64 count);
    void Grow(const T *entries, unsigned __int64 count);
    void GrowAll(const T &entry);
    void GrowAll(const T *entries = nullptr);
    void Append(const CTableXT &table);
    void Insert(unsigned __int64 at, const T &entry, unsigned __int64 count = 1);
    void Insert(unsigned __int64 at, const T *entries, unsigned __int64 count = 1);
    void Remove(unsigned __int64 index, unsigned __int64 count);
    void RemoveLast();
    void RemoveAll();
    void Reset();
    void Reset(unsigned __int64 preused, unsigned __int64 prealloc);
    int AttachElementsToStream(CStream &s);
    int Serialize(CSerializer &serializer);
};

template <class T> inline CTableXT<T>::CTableXT(const CMemParmsT<unsigned __int64> &p) : CTable<T>(p) {}
template <class T> inline CTableXT<T>::CTableXT(const CTableXT &table) : CTable<T>(CMemParmsT<unsigned __int64>()) { Append(table); }
template <class T> inline CTableXT<T>::~CTableXT() {
    if (this->flags.True(2))
        CMemBlockA<0>::Detach();
    else
        RemoveAll();
}
template <class T> inline void CTableXT<T>::SetExternalReadOnly(const void *newmem, unsigned __int64 count) {
    if (this->flags.False(CTable<T>::eReadOnly))
        RemoveAll();
    CTable<T>::SetExternalReadOnly(newmem, count);
}
template <class T> void CTableXT<T>::Setup(const CMemParmsT<unsigned __int64> &parms, unsigned __int64 used) {
    CAllocatorSelect select(this->allocator);
    if (this->flags.False(2))
        RemoveAll();
    CTableA<T, 0>::Setup(parms);
    RAD_ASSERT(used <= parms.Prealloc());
    used = CMath::Min(parms.Prealloc(), used);
    this->SetUsed(used, 0);
    for (unsigned __int64 i = 0; i < used; ++i)
        CMemory::Construct<T>(this->Item_(i));
}
template <class T> inline void CTableXT<T>::Transfer(CTableXT &rhs) { CTable<T>::Transfer(rhs); }
template <class T> void CTableXT<T>::Grow() {
    unsigned __int64 index = this->iused;
    CTableA<T, 0>::Grow();
    CAllocatorSelect select(this->allocator);
    CMemory::Construct<T>(this->Item_(index));
}
template <class T> inline void CTableXT<T>::Grow(const T &entry) { Grow(&entry); }
template <class T> void CTableXT<T>::Grow(const T *entry) {
    CTableA<T, 0>::Grow((const T *)0);
    unsigned __int64 at = this->iused - 1;
    {
        CAllocatorSelect select(this->allocator);
        CMemory::Construct<T>(this->Item_(at));
    }
    if (entry)
        this->SetEntry(at, entry);
}
template <class T> inline void CTableXT<T>::Grow(const T &entry, unsigned __int64 count) { Grow(&entry, count); }
template <class T> inline void CTableXT<T>::Grow(const T *entries, unsigned __int64 count) {
    unsigned __int64 index = this->iused;
    CTableA<T, 0>::Grow((const T *)0, count);
    {
        CAllocatorSelect select(this->allocator);
        for (unsigned __int64 i = index; i < this->iused; ++i)
            CMemory::Construct<T>(this->Item_(i));
    }
    if (entries)
        this->SetEntry(index, entries, this->iused - index);
}
template <class T> inline void CTableXT<T>::GrowAll(const T &entry) { Grow(&entry, this->Unused()); }
template <class T> inline void CTableXT<T>::GrowAll(const T *entries) { Grow(entries, this->Unused()); }
template <class T> inline void CTableXT<T>::Append(const CTableXT &table) {
    this->Reserve(table.Used());
    const unsigned __int64 used = table.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
        Grow(table[i]);
}
template <class T> inline void CTableXT<T>::Insert(unsigned __int64 at, const T &entry, unsigned __int64 count) { Insert(at, &entry, count); }
template <class T> inline void CTableXT<T>::Insert(unsigned __int64 at, const T *entries, unsigned __int64 count) {
    CTableA<T, 0>::Insert(at, (const T *)0, count);
    {
        CAllocatorSelect select(this->allocator);
        for (unsigned __int64 i = at; i < at + count; ++i)
            CMemory::Construct<T>(this->Item_(i));
    }
    if (entries)
        this->SetEntry(at, entries, count);
}
template <class T> inline void CTableXT<T>::Remove(unsigned __int64 index, unsigned __int64 count) {
    RAD_ASSERT(this->flags.False(this->eReadOnly));
    if (index >= this->iused)
        return;
    if (index + count > this->iused)
        count = this->iused - index;
    {
        CAllocatorSelect sel_(this->allocator);
        for (unsigned __int64 i = index; i < index + count; ++i)
            CMemory::Destruct(this->Item_(i));
    }
    unsigned __int64 moventries = this->iused - count - index;
    if (moventries)
        CMemory::Move(this->GetEntry(index), this->GetEntry(index + count), moventries * sizeof(T));
    this->iused -= count;
}
template <class T> inline void CTableXT<T>::RemoveLast() {
    RAD_ASSERT(this->flags.False(this->eReadOnly));
    if (this->iused > 0) {
        this->GetLast().~T();
        --this->iused;
    }
}
template <class T> inline void CTableXT<T>::Reset() {
    if (this->flags.False(this->eReadOnly))
        RemoveAll();
    CTableA<T, 0>::Reset();
}
template <class T> inline void CTableXT<T>::Reset(unsigned __int64 preused, unsigned __int64 prealloc) {
    if (this->flags.False(this->eReadOnly))
        RemoveAll();
    if (this->flags.True(2) || this->flags.True(1)) {
        CTableA<T, 0>::Reset(preused, prealloc);
        return;
    }
    prealloc = CMath::Max(preused, prealloc);
    if (prealloc) {
        const unsigned __int64 pexpand = this->expand;
        this->expand = 1;
        Grow((const T *)0, prealloc);
        this->expand = pexpand;
        this->iused = prealloc;
        this->Optimize();
        this->iused = preused;
    } else {
        this->Optimize();
    }
}

template <class T> inline void CTableXT<T>::RemoveAll() {
    RAD_ASSERT(this->flags.False(this->eReadOnly));
    CAllocatorSelect select(this->allocator);
    for (unsigned __int64 i = 0; i < this->iused; ++i)
        CMemory::Destruct(this->Item_(i));
    this->iused = 0;
}

template <class T> CTableXT<T> &CTableXT<T>::operator=(const CTableXT<T> &table) {
    if (this != &table) {
        RemoveAll();
        if (this->Size() != table.Size()) {
            this->Destructor_();
            this->Constructor_(table.Size());
            this->iallocated = table.iallocated;
        }
        this->SetExpansion(1);
        for (unsigned __int64 i = 0; i < table.Used(); i++)
            Grow(table[i]);
        this->SetExpansion(table.expand);
    }
    return *this;
}

template <class T> int CTableXT<T>::AttachElementsToStream(CStream &stream) {
    unsigned int used;
    RAD_RETURN_ON_ERROR(stream.Read(sizeof(used), (char *)&used, 1));
    if (used == 0)
        return 0;
    if (used != this->Used()) {
        RemoveAll();
        const unsigned __int64 oldexp = this->expand;
        this->expand = 1;
        Grow((const T *)0, used);
        this->expand = oldexp;
    }
    for (unsigned __int64 i = 0; i < this->iused; ++i)
        RAD_RETURN_ON_ERROR(this->Item_(i)->AttachToStream(stream));
    return 0;
}

}

namespace NRadEngine {
template <class T> int CTableXT<T>::Serialize(CSerializer &serializer) {
    unsigned int tused = uint32_(this->Used());
    RAD_RETURN_ON_ERROR(SerializeArraySize(serializer, tused));
    if (tused == 0) {
        if (serializer.SerializeMode() == CSerializer::eRead || serializer.SerializeMode() == CSerializer::eAttach)
            Reset();
        return 0;
    }
    CSerializerEnableBulk b_(serializer, 0);
    if (serializer.SerializeMode() == CSerializer::eRead || serializer.SerializeMode() == CSerializer::eAttach) {
        RemoveAll();
        unsigned __int64 oldexp = this->expand;
        this->expand = 1;
        Grow((const T *)0, tused);
        this->expand = oldexp;
    }
    T *ptr = this->GetEntry(0);
    return SerializeArray(serializer, tused, ptr);
}
}
