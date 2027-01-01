#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/error/errormacros.h"
#include "containers/ctable.h"
#include "containers/csimpletable.h"
#include "containers/cflags.h"
#include "essentials/padding.h"
#include <stddef.h>
#include "essentials/utils.h"
#include "essentials/cmemory.h"

namespace NRadEngine {

class CSerializer;
template <class D, class K> class CSimpleKey {
public:
    K identifier;
    D value;
    int Compare(K k) const {
        return identifier < k ? -1 : (identifier > k ? 1 : 0);
    }
    static __int64 Compare(const CSimpleKey &a, K b) { return a.Compare(b); }
    static __int64 Compare(const CSimpleKey &a, const CSimpleKey &b) {
        return a.identifier < b.identifier ? -1 : (a.identifier > b.identifier ? 1 : 0);
    }
    CSimpleKey() { SetPaddingToZero(); }
    template <class I> int Inspect(I &inspector) {
        SPad<offsetof(CSimpleKey, value) - sizeof(K)> keypad(0);
        SPad<sizeof(CSimpleKey) - offsetof(CSimpleKey, value) - sizeof(D)> valpad(0);
        RAD_INSPECT(identifier);
        RAD_INSPECT(keypad);
        RAD_INSPECT(value);
        RAD_INSPECT(valpad);
        return 0;
    }
    const K &ID() const { return identifier; }
    const D &Value() const { return value; }
    D &Value() { return value; }
    void SetValue(const D &v) { value = v; }
    int Serialize(CSerializer &serializer);
    void SetPaddingToZero() {
        char *start = (char *)this;
        char *valuestart = (char *)&value;
        __int64 midpadsz = (valuestart - start) - sizeof(K);
        if (midpadsz > 0)
            CMemory::Fill(start + sizeof(K), 0, midpadsz);
        __int64 endpadsz = sizeof(*this) - ((valuestart - start) + sizeof(D));
        if (endpadsz > 0)
            CMemory::Fill(start + (valuestart - start) + sizeof(D), 0, endpadsz);
    }
};

template <class D, template <class> class T, class K> class CSimpleKeyTable : public T<CSimpleKey<D, K> > {
public:
    typedef CSimpleKey<D, K> Key;
    enum { eUnsorted = 1 };
    CFlagsT<unsigned int, 1> status;
    SPad<4> padding;
    void SetSorted() { status.Clear(eUnsorted); }
    void SetUnsorted() { status.Set(eUnsorted); }
    void Prepare() {
        if (Unsorted()) {
            this->template Sort<Key>();
            SetSorted();
        }
    }
    CSimpleKeyTable(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>())
        : T<CSimpleKey<D, K> >(p), status(0), padding(0) {}
    ~CSimpleKeyTable() {}
    int Serialize(CSerializer &serializer);
    unsigned int Unsorted() const { return status.True(eUnsorted); }
    unsigned __int64 FindKey(K key) {
        if (this->Used() == 0)
            return (unsigned __int64)-1;
        Prepare();
        return this->template BinarySearch<CSimpleKey<D, K>, K>(key);
    }
    __forceinline unsigned int FindKey(K key, unsigned __int64 &index) const {
        if (this->Used() == 0) {
            index = 0;
            return 0;
        }
        RAD_ASSERT(Unsorted() == false);
        return this->BinarySearch(key, index);
    }
    unsigned __int64 FindKey(K key) const {
        if (this->Used() == 0)
            return (unsigned __int64)-1;
        RAD_ASSERT(Unsorted() == false);
        return this->template BinarySearch<CSimpleKey<D, K>, K>(key);
    }
    unsigned int FindKey(K key, unsigned __int64 &index) {
        if (this->Used() == 0) {
            index = 0;
            return 0;
        }
        Prepare();
        return this->template BinarySearch<Key, K>(key, index);
    }
    void AddKey(K identifier) {
        this->Grow();
        Key &key = this->GetLast();
        key.identifier = identifier;
        key.SetPaddingToZero();
        SetUnsorted();
    }
    void AddKey(K identifier, const D &value) {
        this->Grow();
        Key &key = this->GetLast();
        key.identifier = identifier;
        key.value = value;
        key.SetPaddingToZero();
        SetUnsorted();
    }
    unsigned int AddKeySorted(K identifier) {
        unsigned __int64 index;
        if (this->BinarySearch(identifier, index))
            return 0;
        AddKeyAtIndex(identifier, index);
        return 1;
    }
    unsigned int AddKeySorted(K identifier, const D &value) {
        unsigned __int64 index;
        if (this->BinarySearch(identifier, index))
            return 0;
        AddKeyAtIndex(identifier, value, index);
        return 1;
    }
    unsigned __int64 InsertSorted(K identifier, const D &value) { return InsertSorted(identifier, &value); }
    unsigned __int64 InsertSorted(K identifier, const D *value) {
        unsigned __int64 index = (unsigned __int64)-1;
        if (!FindKey(identifier, index)) {
            Key key;
            key.identifier = identifier;
            if (value)
                key.value = *value;
            this->Insert(index, key);
        } else if (value) {
            GetKey(index)->value = *value;
        }
        return index;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_RETURN_ON_ERROR((T<CSimpleKey<D, K> >::Inspect(inspector)));
        RAD_INSPECT(status);
        RAD_INSPECT(padding);
        return 0;
    }
    void RemoveKey(K key) {
        const unsigned __int64 at = FindKey(key);
        RAD_ASSERT(at != (unsigned __int64)-1);
        this->Remove(at, 1);
    }
    void RemoveKeyAt(K, unsigned __int64 at) { RAD_ASSERT(at != (unsigned __int64)-1 && at < this->Used()); RAD_ASSERT(key && key->ID() == identifier); this->Remove(at, 1); }
    void RemoveKeyAt(unsigned __int64 at) { RAD_ASSERT(at != (unsigned __int64)-1 && at < this->Used()); this->Remove(at); }
    void RemoveAllKeys() {
        this->RemoveAll();
        SetSorted();
    }
    Key &operator[](unsigned __int64 i) const { return *this->GetEntry(i); }
    Key *GetKey(unsigned __int64 i) const { return this->GetEntry(i); }
    const K &GetKeyID(unsigned __int64 i) const { return this->GetEntry(i)->ID(); }
    D &GetValue(unsigned __int64 i) const { return this->GetEntry(i)->Value(); }
    int AttachToStream(CStream &stream) {
        RAD_RETURN_ON_ERROR((T<CSimpleKey<D, K> >::AttachToStream(stream)));
        RAD_RETURN_ON_ERROR(stream.Read(sizeof(status), (char *)&status, 1));
        return 0;
    }
    void AddKeyAtIndex(K identifier, unsigned __int64 index) {
        RAD_ASSERT(index <= this->Used());
        RAD_ASSERT(index == 0 || (*this)[index - 1].identifier <= identifier);
        RAD_ASSERT(index == this->Used() || (*this)[index].identifier >= identifier);
        this->Insert(index, 0);
        Key &key = T<CSimpleKey<D, K> >::operator[](index);
        key.identifier = identifier;
        key.SetPaddingToZero();
    }
    void AddKeyAtIndex(K identifier, const D &value, unsigned __int64 index) {
        RAD_ASSERT(index <= this->Used());
        RAD_ASSERT(index == 0 || (*this)[index - 1].identifier <= identifier);
        RAD_ASSERT(index == this->Used() || (*this)[index].identifier >= identifier);
        this->Insert(index, 0);
        Key &key = T<CSimpleKey<D, K> >::operator[](index);
        key.identifier = identifier;
        key.value = value;
        key.SetPaddingToZero();
    }
};

}
namespace NRadEngine {
}

#include "io/serialize.h"
namespace NRadEngine {
template <class D, class K> int CSimpleKey<D, K>::Serialize(CSerializer &s) {
    char *start = (char *)this;
    char *valueaddr = (char *)&value;
    RAD_RETURN_ON_ERROR(SerializeItem(s, identifier, RAD_SYM("identifier")));
    unsigned __int64 midpadsz = (valueaddr - start) - sizeof(K);
    void *midpad = start + sizeof(K);
    RAD_RETURN_ON_ERROR(SerializePadSize(s, midpadsz, midpad, __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(s, value, RAD_SYM("value")));
    unsigned __int64 endpadsz = sizeof(*this) - ((valueaddr - start) + sizeof(D));
    void *endpad = start + (valueaddr - start) + sizeof(D);
    RAD_RETURN_ON_ERROR(SerializePadSize(s, endpadsz, endpad, __FILE__, __LINE__));
    return 0;
}
template <class D, template <class> class T, class K> int CSimpleKeyTable<D, T, K>::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR((T<CSimpleKey<D, K> >::Serialize(serializer)));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, status, RAD_SYM("status")));
    return 0;
}
}
