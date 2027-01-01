#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPOIType; }
namespace NRadEngine { class CPOITypeList; }
namespace NRadEngine { class CPOIMinimum; }
namespace NRadEngine { class CPOIMinimumList; }
namespace NRadEngine { class CPOIConfigData; }
namespace NRadEngine {
class CPOIType : public ::NRadEngine::CDynStruct {
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOIType(const ::NRadEngine::CPOIType &);
public:
    CPOIType(const ::NRadEngine::CPOIType::CDef &, unsigned __int64);
    CPOIType();
private:
    const ::NRadEngine::CPOIType & operator=(const ::NRadEngine::CPOIType &);
public:
    static const ::NRadEngine::CPOIType::CDef & Definition();
    ::NRadEngine::CSymbol64 name;
    float priority;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
};
}
static_assert(sizeof(::NRadEngine::CPOIType) == 24, "sizeof NRadEngine::CPOIType");
static_assert(offsetof(::NRadEngine::CPOIType, name) == 8, "offsetof NRadEngine::CPOIType::name");
static_assert(offsetof(::NRadEngine::CPOIType, priority) == 16, "offsetof NRadEngine::CPOIType::priority");
static_assert(offsetof(::NRadEngine::CPOIType, flags) == 20, "offsetof NRadEngine::CPOIType::flags");
static_assert(sizeof(::NRadEngine::CPOIType::CDef) == 32, "sizeof NRadEngine::CPOIType::CDef");
namespace NRadEngine {
class CPOITypeList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOITypeList(const ::NRadEngine::CPOITypeList &);
public:
    CPOITypeList(const ::NRadEngine::CPOITypeList::CDef &, unsigned __int64);
    CPOITypeList();
private:
    const ::NRadEngine::CPOITypeList & operator=(const ::NRadEngine::CPOITypeList &);
public:
    static const ::NRadEngine::CPOITypeList::CDef & Definition();
    const ::NRadEngine::CPOIType & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPOITypeList) == 8, "sizeof NRadEngine::CPOITypeList");
static_assert(sizeof(::NRadEngine::CPOITypeList::CDef) == 40, "sizeof NRadEngine::CPOITypeList::CDef");
namespace NRadEngine {
class CPOIMinimum : public ::NRadEngine::CDynStruct {
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOIMinimum(const ::NRadEngine::CPOIMinimum &);
public:
    CPOIMinimum(const ::NRadEngine::CPOIMinimum::CDef &, unsigned __int64);
    CPOIMinimum();
private:
    const ::NRadEngine::CPOIMinimum & operator=(const ::NRadEngine::CPOIMinimum &);
public:
    static const ::NRadEngine::CPOIMinimum::CDef & Definition();
    ::NRadEngine::CSymbol64 name;
    float minimum;
    ::NRadEngine::SPad<4> pad;
};
}
static_assert(sizeof(::NRadEngine::CPOIMinimum) == 24, "sizeof NRadEngine::CPOIMinimum");
static_assert(offsetof(::NRadEngine::CPOIMinimum, name) == 8, "offsetof NRadEngine::CPOIMinimum::name");
static_assert(offsetof(::NRadEngine::CPOIMinimum, minimum) == 16, "offsetof NRadEngine::CPOIMinimum::minimum");
static_assert(offsetof(::NRadEngine::CPOIMinimum, pad) == 20, "offsetof NRadEngine::CPOIMinimum::pad");
static_assert(sizeof(::NRadEngine::CPOIMinimum::CDef) == 32, "sizeof NRadEngine::CPOIMinimum::CDef");
namespace NRadEngine {
class CPOIMinimumList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOIMinimumList(const ::NRadEngine::CPOIMinimumList &);
public:
    CPOIMinimumList(const ::NRadEngine::CPOIMinimumList::CDef &, unsigned __int64);
    CPOIMinimumList();
private:
    const ::NRadEngine::CPOIMinimumList & operator=(const ::NRadEngine::CPOIMinimumList &);
public:
    static const ::NRadEngine::CPOIMinimumList::CDef & Definition();
    const ::NRadEngine::CPOIMinimum & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPOIMinimumList) == 8, "sizeof NRadEngine::CPOIMinimumList");
static_assert(sizeof(::NRadEngine::CPOIMinimumList::CDef) == 40, "sizeof NRadEngine::CPOIMinimumList::CDef");
namespace NRadEngine {
class CPOIConfigData : public ::NRadEngine::CDynDataRoot {
public:
    class CDef : public ::NRadEngine::CDynDataRoot::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOIConfigData(const ::NRadEngine::CPOIConfigData &);
public:
    CPOIConfigData(const ::NRadEngine::CPOIConfigData::CDef &, unsigned __int64);
    CPOIConfigData();
private:
    const ::NRadEngine::CPOIConfigData & operator=(const ::NRadEngine::CPOIConfigData &);
public:
    static const ::NRadEngine::CPOIConfigData::CDef & Definition();
    unsigned int TypesValid() const;
    ::NRadEngine::CSymbol64 TypesType() const;
    const ::NRadEngine::CPOITypeList & Types() const;
    ::NRadEngine::CPOITypeList & Types();
    unsigned int TypesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 TypesCount() const;
    unsigned int MinimumsValid() const;
    ::NRadEngine::CSymbol64 MinimumsType() const;
    const ::NRadEngine::CPOIMinimumList & Minimums() const;
    ::NRadEngine::CPOIMinimumList & Minimums();
    unsigned int MinimumsIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 MinimumsCount() const;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CPOIConfigData) == 16, "sizeof NRadEngine::CPOIConfigData");
static_assert(sizeof(::NRadEngine::CPOIConfigData::CDef) == 32, "sizeof NRadEngine::CPOIConfigData::CDef");
