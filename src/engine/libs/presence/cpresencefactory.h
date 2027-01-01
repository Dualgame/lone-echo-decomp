#pragma once
#include "essentials/csymbol64.h"
#include "essentials/cglobal.h"
#include "containers/clinkedlist.h"

#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CFactoryBase; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine {
class CFactoryList : public ::NRadEngine::CKeyT<::NRadEngine::CSymbol64> {
public:
    ::NRadEngine::CLinkedList<::NRadEngine::CFactoryBase> list;
};
}
static_assert(sizeof(::NRadEngine::CFactoryList) == 104, "sizeof NRadEngine::CFactoryList");
static_assert(offsetof(::NRadEngine::CFactoryList, list) == 80, "offsetof NRadEngine::CFactoryList::list");
namespace NRadEngine {
class CFactoryCategory : public ::NRadEngine::CKeyT<::NRadEngine::CSymbol64> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    CFactoryCategory(const ::NRadEngine::CPresenceInit &);
    ::NRadEngine::CFactoryBase * FindFactory(::NRadEngine::CSymbol64);
    ::NRadEngine::CKeyTableT<::NRadEngine::CKeyT<::NRadEngine::CSymbol64> > identities;
};
}
static_assert(sizeof(::NRadEngine::CFactoryCategory) == 136, "sizeof NRadEngine::CFactoryCategory");
static_assert(offsetof(::NRadEngine::CFactoryCategory, identities) == 80, "offsetof NRadEngine::CFactoryCategory::identities");
namespace NRadEngine {

class CPresence;
class CPresenceInit;
class CFactoryCategory;

class CFactoryBase : public CLinkedNode<CFactoryBase> {
public:
    __int64 references;
    CSymbol64 category;
    CSymbol64 identity;
    CFactoryBase() : references(0), category(kEmptySymbol), identity(kEmptySymbol) {}
    virtual ~CFactoryBase() {}
    virtual CPresence *ConstructInstance(void *, CPresenceInit *) = 0;
    virtual CPresence *CreateInstance(CPresenceInit *) = 0;
    virtual void *CreateData() = 0;
    CSymbol64 Category() const { return category; }
    CSymbol64 Identity() const { return identity; }
    void SetCategory(CSymbol64 c) { category = c; }
    void SetIdentity(CSymbol64 i) { identity = i; }
    virtual unsigned __int64 SizeOfInstance() const = 0;
    virtual unsigned int IsA(CSymbol64, CSymbol64) const = 0;
    void AddReference() { ++references; }
    void RemoveReference() { --references; }
    __int64 References() const { return references; }
};
static_assert(sizeof(::NRadEngine::CFactoryBase) == 56, "sizeof NRadEngine::CFactoryBase");

class CPresenceFactory {
public:
    CKeyTableT<CKeyT<CSymbol64> > categories;
protected:
    CFactoryBase *FindFactory(CSymbol64, CSymbol64, CSymbol64, CSymbol64, unsigned __int64 &, unsigned __int64 &);
public:
    CFactoryBase *FindFactory(CSymbol64, CSymbol64);
protected:
    void InstallFactory(CFactoryBase *, unsigned __int64, unsigned __int64);
    void UninstallFactory(CFactoryBase *, CSymbol64, CSymbol64);
public:
    template <class T, template <class> class F> F<T> *RegisterFactory(CSymbol64 category, CSymbol64 identity);
    template <class T, template <class> class F> void ReleaseFactory(F<T> *factory) {
        RAD_ASSERT(factory != nullptr);
        ReleaseFactory(factory, factory->Category(), factory->Identity());
    }
    template <class T, template <class> class F> void ReleaseFactory(F<T> *factory, CSymbol64 category, CSymbol64 identity) {
        factory->RemoveReference();
        if (factory->References() == 0)
            UninstallFactory(factory, category, identity);
    }
    void Purge();
    CFactoryCategory *FindCategory(CSymbol64);
    unsigned __int64 SizeOfInstance(CSymbol64, CSymbol64);
    CPresence *ConstructInstance(void *, CSymbol64, CSymbol64, CPresenceInit *);
    CPresence *CreateInstance(CSymbol64, CSymbol64, CPresenceInit *);
    template <class T> T *CreateInstance(CSymbol64 identity, CPresenceInit *init) { return static_cast<T *>(CreateInstance(T::Category_(), identity, init)); }
    void DestroyInstance(CPresence *);
};
static_assert(sizeof(::NRadEngine::CPresenceFactory) == 56, "sizeof NRadEngine::CPresenceFactory");

}

namespace NRadEngine {
inline void ReleasePresence(const CPresence *presence)
{
    CAllocator *const previous = CMemoryContext::CurrentPtr();
    CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
    CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(presence));
    CMemoryContext::SetCurrent(previous);
}
}

#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
template <class T> inline T *CreatePresence(CSymbol64 identity, CPresenceInit *init) {
    CGlobal<CPresenceFactory> factory(0);
    return factory->CreateInstance<T>(identity, init);
}
}

namespace NRadEngine {
inline CFactoryCategory::CFactoryCategory(const CPresenceInit &init) : CKeyT<CSymbol64>(init), identities(CMemParmsT<unsigned __int64>(0, 64)) {}
}

namespace NRadEngine {
inline unsigned int CFactoryCategory::StaticIsA(CSymbol64 category, CSymbol64 identity) {
    if (category == Category_() && identity == Identity_())
        return 1;
    return CKeyT<CSymbol64>::StaticIsA(category, identity);
}
inline unsigned int CFactoryCategory::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
}

#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/clinkedlist.h"
namespace NRadEngine {
inline CFactoryBase *CFactoryCategory::FindFactory(CSymbol64 identity) {
    unsigned __int64 identidx = identities.FindKey(identity);
    if (identidx == (unsigned __int64)-1)
        return 0;
    CFactoryList *factorylist = prcast_<CFactoryList>(identities.GetKey(identidx));
    RAD_ASSERT(factorylist != 0);
    RAD_ASSERT(factorylist->list.Head() != 0);
    return factorylist->list.Head();
}
inline CFactoryCategory *CPresenceFactory::FindCategory(CSymbol64 category) {
    unsigned __int64 indexcat = categories.FindKey(category);
    if (indexcat == (unsigned __int64)-1)
        return 0;
    return prcast_<CFactoryCategory>(categories.GetKey(indexcat));
}
}

namespace NRadEngine {
inline void CFactoryCategory::StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) {
    if (!depth) {
        category = CKeyT<CSymbol64>::Category_();
        identity = CKeyT<CSymbol64>::Identity_();
    } else
        CKeyT<CSymbol64>::StaticParentInfo(category, identity, depth - 1);
}
inline void CFactoryCategory::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include <new>
namespace NRadEngine {
template <class T, template <class> class F> F<T> *CPresenceFactory::RegisterFactory(CSymbol64 category, CSymbol64 identity) {
    unsigned __int64 categoryindex, factoryindex;
    F<T> *factory = (F<T> *)FindFactory(T::Category_(), T::Identity_(), category, identity, categoryindex, factoryindex);
    if (!factory) {
        factory = RAD_NEW(F<T>)();
        factory->SetCategory(T::Category_());
        factory->SetIdentity(T::Identity_());
        InstallFactory(factory, categoryindex, factoryindex);
    }
    factory->AddReference();
    return factory;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CFactoryCategory::Category_() { return RAD_SYM("CFactoryCategory"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CFactoryCategory::Identity_() { return RAD_SYM("CFactoryCategory"); }

namespace NRadEngine {
inline const CPresenceInit &CFactoryCategory::DefaultInit()
{
    static CPresenceInit init(RAD_SYM("CFactoryCategory"), RAD_SYM("CFactoryCategory"));
    return init;
}
}
