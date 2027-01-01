#pragma once
#include "presence/cpresencefactory.h"
#include "essentials/cglobal.h"
namespace NRadEngine {
template <class T> class CFactory : public CFactoryBase {
public:
    virtual CPresence *ConstructInstance(void *, CPresenceInit *);
    virtual CPresence *CreateInstance(CPresenceInit *);
    virtual void *CreateData();
    virtual unsigned __int64 SizeOfInstance() const;
    virtual unsigned int IsA(CSymbol64, CSymbol64) const;
};
}

namespace NRadEngine {

template <class T, template <class> class F> class CFactoryInstaller {
public:
    F<T> *factory;
    CFactoryInstaller();
    virtual ~CFactoryInstaller();
    F<T> *Factory() const { return factory; }
};

template <class T, template <class> class F> CFactoryInstaller<T, F>::CFactoryInstaller() {
    factory = CGlobal<CPresenceFactory>(nullptr)->template RegisterFactory<T, F>(T::Category_(), T::Identity_());
}
template <class T, template <class> class F> CFactoryInstaller<T, F>::~CFactoryInstaller() {
    RAD_ASSERT(factory != nullptr);
    CGlobal<CPresenceFactory>(nullptr)->ReleaseFactory(factory);
}

}

#include "containers/ctable.h"
namespace NRadEngine {

template <class T, class B, template <class> class F> class CFactoryOverrideInstaller : public CFactoryInstaller<T, F> {
public:
    struct SFactoryOverride {
        F<T> *factory;
        CSymbol64 cat;
        CSymbol64 ident;
        SFactoryOverride(F<T> *f, CSymbol64 c, CSymbol64 i) : factory(f), cat(c), ident(i) {}
    };
    CTable<SFactoryOverride> overrides;
    CFactoryOverrideInstaller();
    virtual ~CFactoryOverrideInstaller();
};

template <class T, class B, template <class> class F> CFactoryOverrideInstaller<T, B, F>::CFactoryOverrideInstaller() {
    RAD_ASSERT(T::StaticIsA(B::Category_(), B::Identity_()));
    CGlobal<CPresenceFactory> presencefactory(nullptr);
    CSymbol64 pcat = B::Category_();
    CSymbol64 pident = B::Identity_();
    CSymbol64 cat;
    CSymbol64 ident;
    unsigned __int64 depth = 0;
    RAD_ASSERT(T::Category_() != pcat || T::Identity_() != pident);
    do {
        T::StaticParentInfo(cat, ident, depth++);
        F<T> *curr = presencefactory->template RegisterFactory<T, F>(cat, ident);
        overrides.Grow(SFactoryOverride(curr, cat, ident));
    } while (cat != pcat || ident != pident);
}

template <class T, class B, template <class> class F> CFactoryOverrideInstaller<T, B, F>::~CFactoryOverrideInstaller() {
    CGlobal<CPresenceFactory> presencefactory(nullptr);
    const unsigned __int64 count = overrides.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        SFactoryOverride &entry = overrides[i];
        presencefactory->ReleaseFactory(entry.factory, entry.cat, entry.ident);
    }
    overrides.Reset();
}

}

#include "engine/libs/essentials/cmemory.h"
#include <utility>
namespace NRadEngine {
template <class T> CPresence *CFactory<T>::ConstructInstance(void *mem, CPresenceInit *init)
{
    typedef typename std::decay<decltype(T::DefaultInit())>::type TInit;
    T *result;
    if (init) {
        result = CMemory::Construct<T>(mem, static_cast<TInit &>(*init));
    } else {
        TInit defaultinit(T::DefaultInit());
        result = CMemory::Construct<T>(mem, defaultinit);
    }
    RAD_ASSERT(result != 0);
    RAD_ASSERT(result->Category() == T::Category_());
    RAD_ASSERT(result->Identity() == T::Identity_());
    return result;
}
}

#include <new>
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
template <class T> CPresence *CFactory<T>::CreateInstance(CPresenceInit *data) {
    typedef typename std::decay<decltype(T::DefaultInit())>::type TInit;
    T *result;
    if (data)
        result = RAD_NEW(T)(*static_cast<const TInit *>(data));
    else
        result = RAD_NEW(T)(T::DefaultInit());
    return result;
}
}

namespace NRadEngine {
template <class T> void *CFactory<T>::CreateData() { return nullptr; }
}

namespace NRadEngine {
template <class T> unsigned int CFactory<T>::IsA(CSymbol64 category, CSymbol64 identity) const { return T::StaticIsA(category, identity); }
template <class T> unsigned __int64 CFactory<T>::SizeOfInstance() const { return sizeof(T); }
}
