#pragma once

#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndata.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CDynTypeNameArray; }
namespace NRadEngine { class CDynTypeName; }
namespace NRadEngine { template <class T0> class CDynTarget; }
namespace NRadEngine { class CDynData; }
namespace NRadEngine { class CDynDataRoot; }
namespace NRadEngine {
class CDynTypeName : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CDynTypeName::CDef & Definition();
    CDynTypeName(const ::NRadEngine::CDynTypeName::CDef &, unsigned short);
    CDynTypeName();
    ::NRadEngine::CSymbol64 id;
    ::NRadEngine::CSymbol64 classname;
    ::NRadEngine::CDynOffset parent;
    unsigned int IsA(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CDynTypeName) == 24, "sizeof NRadEngine::CDynTypeName");
static_assert(offsetof(::NRadEngine::CDynTypeName, id) == 0, "offsetof NRadEngine::CDynTypeName::id");
static_assert(offsetof(::NRadEngine::CDynTypeName, classname) == 8, "offsetof NRadEngine::CDynTypeName::classname");
static_assert(offsetof(::NRadEngine::CDynTypeName, parent) == 16, "offsetof NRadEngine::CDynTypeName::parent");
static_assert(sizeof(::NRadEngine::CDynTypeName::CDef) == 32, "sizeof NRadEngine::CDynTypeName::CDef");
namespace NRadEngine {
class CDynTypeNameArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CDynTypeNameArray(const ::NRadEngine::CDynTypeNameArray &);
public:
    CDynTypeNameArray(const ::NRadEngine::CDynTypeNameArray::CDef &, unsigned __int64);
    CDynTypeNameArray();
private:
    const ::NRadEngine::CDynTypeNameArray & operator=(const ::NRadEngine::CDynTypeNameArray &);
public:
    static const ::NRadEngine::CDynTypeNameArray::CDef & Definition();
    const ::NRadEngine::CDynTypeName & operator[](unsigned __int64) const;
    ::NRadEngine::CDynTypeName & operator[](unsigned __int64);
    static __int64 Compare(const ::NRadEngine::CDynTypeName &, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::CDynTypeName &, const ::NRadEngine::CDynTypeName &);
    void Sort();
    unsigned __int64 IndexOf(::NRadEngine::CSymbol64) const;
    unsigned int InsertIndex(::NRadEngine::CSymbol64, unsigned __int64 &) const;
    const ::NRadEngine::CDynTypeName * Find(::NRadEngine::CSymbol64) const;
    unsigned int Find(const ::NRadEngine::CDynTypeName * &, ::NRadEngine::CSymbol64) const;
    unsigned int Find(::NRadEngine::CDynTarget<::NRadEngine::CDynTypeName> &, ::NRadEngine::CSymbol64);
    unsigned int FindOrAdd(::NRadEngine::CDynTarget<::NRadEngine::CDynTypeName> &, ::NRadEngine::CSymbol64);
    static void InitTypes(::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> &, ::NRadEngine::CDynData &);
};
}
static_assert(sizeof(::NRadEngine::CDynTypeNameArray) == 16, "sizeof NRadEngine::CDynTypeNameArray");
static_assert(sizeof(::NRadEngine::CDynTypeNameArray::CDef) == 48, "sizeof NRadEngine::CDynTypeNameArray::CDef");
namespace NRadEngine {
class CDynDataRoot : public ::NRadEngine::CDynStruct {
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    ::NRadEngine::CDynOffset type;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CDynDataRoot(const ::NRadEngine::CDynDataRoot &);
public:
    CDynDataRoot(const ::NRadEngine::CDynDataRoot::CDef &, unsigned __int64);
    CDynDataRoot();
private:
    const ::NRadEngine::CDynDataRoot & operator=(const ::NRadEngine::CDynDataRoot &);
public:
    static const ::NRadEngine::CDynDataRoot::CDef & Definition();
    unsigned int TypeNamesValid() const;
    ::NRadEngine::CSymbol64 TypeNamesType() const;
    const ::NRadEngine::CDynTypeNameArray & TypeNames() const;
    ::NRadEngine::CDynTypeNameArray & TypeNames();
    unsigned int TypeNamesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 TypeNamesCount() const;
    ::NRadEngine::CSymbol64 RootType() const;
};
}
static_assert(sizeof(::NRadEngine::CDynDataRoot) == 16, "sizeof NRadEngine::CDynDataRoot");
static_assert(offsetof(::NRadEngine::CDynDataRoot, type) == 8, "offsetof NRadEngine::CDynDataRoot::type");
static_assert(sizeof(::NRadEngine::CDynDataRoot::CDef) == 32, "sizeof NRadEngine::CDynDataRoot::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CDynDataRoot::ClassName() { return RAD_SYM("CDynDataRoot"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynDataRoot::Type() { return RAD_SYM("DynDataRoot"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynTypeName::ClassName() { return RAD_SYM("CDynTypeName"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynTypeName::Type() { return RAD_SYM("DynTypeName"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynTypeNameArray::ClassName() { return RAD_SYM("CDynTypeNameArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynTypeNameArray::Type() { return RAD_SYM("DynTypeNameArray"); }
