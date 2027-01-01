#pragma once
#include "engine/libs/presence/cpresence.h"

namespace NRadEngine {
class CPresenceInit;
template <class T> class CKeyTableT;
template <class K> class CKeyT : public CPresence {
public:
    K identifier;
    CKeyTableT<CKeyT<K> > *table;
    unsigned __int64 refs;
protected:
    __int64 Compare(K k) const { return identifier < k ? -1 : (identifier > k ? 1 : 0); }
public:
    static __int64 Compare(const CKeyT *const &a, const CKeyT *const &b) { return a->Compare(b->identifier); }
    static __int64 Compare(const CKeyT *const &a, K b) { return a->Compare(b); }
    static CSymbol64 Category_() { return RAD_SYM("CKeyT<T>"); }
    static CSymbol64 Identity_() { return RAD_SYM("CKeyT<T>"); }
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) {
        if (category == Category_() && identity == Identity_())
            return 1;
        return CPresence::StaticIsA(category, identity);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) {
        if (!depth) {
            category = CPresence::Category_();
            identity = CPresence::Identity_();
        } else
            CPresence::StaticParentInfo(category, identity, depth - 1);
    }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const CPresenceInit &DefaultInit() {
        static CPresenceInit init(Category_(), Identity_());
        return init;
    }
    CKeyT(const CPresenceInit &init = DefaultInit());
    virtual ~CKeyT() {
        RAD_ASSERT(refs == 0);
        CKeyTableT<CKeyT<K> > *owner = table;
        if (owner) {
            table = 0;
            owner->RemoveKeyById(identifier);
        }
    }
};
}

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
template <class T> class CKeyTableT : public CTable<T *> {
protected:
    unsigned int Unsorted() const;
    void SetSorted();
    void SetUnsorted();
public:
    CKeyTableT(const CMemParmsT<unsigned __int64> &parms = CMemParmsT<unsigned __int64>(0, 64));
    ~CKeyTableT();
    void Prepare();
    T &operator[](unsigned __int64) const;
    T *GetKey(unsigned __int64) const;
    unsigned __int64 FindKey(CSymbol64);
    unsigned int FindKey(CSymbol64, unsigned __int64 &);
    unsigned __int64 FindKey(CSymbol64) const;
    void AddKey(CSymbol64, T *);
    void AddKeyByIndex(CSymbol64, T *, unsigned __int64);
    void RemoveKeyById(CSymbol64);
    void RenameKeyById(CSymbol64, CSymbol64);
    void AddKeyReferenceById(CSymbol64);
    void RemoveKeyReferenceById(CSymbol64);
    void RemoveKeyByIndex(unsigned __int64);
    void RenameKeyByIndex(unsigned __int64, CSymbol64);
    void AddKeyReferenceByIndex(unsigned __int64);
    void RemoveKeyReferenceByIndex(unsigned __int64);
    void RemoveAllUnreferencedKeys();
    void RemoveAllKeys(unsigned int);
};
static_assert(sizeof(CKeyTableT<CKeyT<CSymbol64> >) == 56, "sizeof CKeyTableT<CKeyT<CSymbol64> >");
}

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
namespace NRadEngine { template <class T0> class CKeyTableT; }
namespace NRadEngine { class CSymbol64; }

template <class T> inline NRadEngine::CKeyTableT<T>::~CKeyTableT() { RemoveAllKeys(0); }

template <class T> inline NRadEngine::CKeyTableT<T>::CKeyTableT(const NRadEngine::CMemParmsT<unsigned __int64> &parms) : NRadEngine::CTable<T *>(parms) {}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
template <class T> inline unsigned int CKeyTableT<T>::Unsorted() const { return this->flags.True(4, 0); }
template <class T> inline void CKeyTableT<T>::SetSorted() { this->flags.Clear(4, 0); }
template <class T> inline void CKeyTableT<T>::Prepare()
{
    if (Unsorted()) {
        this->template Sort<T>();
        SetSorted();
    }
}
template <class T> inline unsigned int CKeyTableT<T>::FindKey(CSymbol64 id, unsigned __int64 &index)
{
    if (this->iused == 0) {
        index = 0;
        return 0;
    }
    Prepare();
    return this->template BinarySearch<T, CSymbol64>(id, index);
}
template <class T> inline T *CKeyTableT<T>::GetKey(unsigned __int64 index) const { return *this->GetEntry(index); }
template <class T> inline void CKeyTableT<T>::AddKeyByIndex(CSymbol64 id, T *presence, unsigned __int64 index)
{
    do { } while (0);
    do { } while (0);
    do { } while (0);
    do { } while (0);
    do { } while (0);
    do { } while (0);
    presence->identifier = id;
    presence->table = this;
    this->Insert(index, presence, 1);
}
}

namespace NRadEngine {
template <class T> inline unsigned __int64 CKeyTableT<T>::FindKey(CSymbol64 id)
{
    if (this->iused == 0)
        return (unsigned __int64)-1;
    Prepare();
    return this->template BinarySearch<T, CSymbol64>(id);
}
}

namespace NRadEngine {
template <class T> inline void CKeyTableT<T>::RemoveKeyById(CSymbol64 id)
{
    unsigned __int64 index = FindKey(id);
    if (index != (unsigned __int64)-1)
        RemoveKeyByIndex(index);
}
}

namespace NRadEngine {
template <class T> inline void CKeyTableT<T>::RemoveKeyByIndex(unsigned __int64 index)
{
    T *key = GetKey(index);
    RAD_ASSERT(key != 0);
    if (key != 0 && key->table != 0) {
        RAD_ASSERT(key->table == this);
        key->table = 0;
        CAllocatorSelect allocatorselect(&key->Allocator());
        RAD_DELETE(key);
    }
    this->Remove(index, 1);
}
}

namespace NRadEngine {
template <class T> inline void CKeyTableT<T>::RemoveAllKeys(unsigned int)
{
    for (unsigned __int64 i = 0; i < this->iused; ++i) {
        T *key = GetKey(i);
        RAD_ASSERT(key != 0 && key->table == this);
        key->table = 0;
        CAllocatorSelect allocatorselect(&key->Allocator());
        RAD_DELETE(key);
    }
    this->RemoveAll();
    SetSorted();
}
}

namespace NRadEngine {
template <class K> inline CKeyT<K>::CKeyT(const CPresenceInit &init) : CPresence(init), identifier(), table(0), refs(0) {}
}
