#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPOIGameDataList; }
namespace NRadEngine { class CPOIGameData; }
namespace NRadEngine { class CPOIGameDatatRoot; }
namespace NRadEngine {
class CPOIGameData : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CPOIGameData::CDef & Definition();
    CPOIGameData(const ::NRadEngine::CPOIGameData::CDef &, unsigned short);
    CPOIGameData();
    void SetIdentity();
    ::NRadEngine::CSymbol64 identity;
    unsigned short id;
    ::NRadEngine::SPad<6> pad;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CPOIGameData) == 16, "sizeof NRadEngine::CPOIGameData");
static_assert(offsetof(::NRadEngine::CPOIGameData, identity) == 0, "offsetof NRadEngine::CPOIGameData::identity");
static_assert(offsetof(::NRadEngine::CPOIGameData, id) == 8, "offsetof NRadEngine::CPOIGameData::id");
static_assert(offsetof(::NRadEngine::CPOIGameData, pad) == 10, "offsetof NRadEngine::CPOIGameData::pad");
static_assert(sizeof(::NRadEngine::CPOIGameData::CDef) == 32, "sizeof NRadEngine::CPOIGameData::CDef");
namespace NRadEngine {
class CPOIGameDataList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CPOIGameDataList(const ::NRadEngine::CPOIGameDataList &);
public:
    CPOIGameDataList(const ::NRadEngine::CPOIGameDataList::CDef &, unsigned __int64);
    CPOIGameDataList();
private:
    const ::NRadEngine::CPOIGameDataList & operator=(const ::NRadEngine::CPOIGameDataList &);
public:
    static const ::NRadEngine::CPOIGameDataList::CDef & Definition();
    const ::NRadEngine::CPOIGameData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPOIGameDataList) == 8, "sizeof NRadEngine::CPOIGameDataList");
static_assert(sizeof(::NRadEngine::CPOIGameDataList::CDef) == 40, "sizeof NRadEngine::CPOIGameDataList::CDef");
namespace NRadEngine {
class CPOIGameDatatRoot : public ::NRadEngine::CDynDataRoot {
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
    CPOIGameDatatRoot(const ::NRadEngine::CPOIGameDatatRoot &);
public:
    CPOIGameDatatRoot(const ::NRadEngine::CPOIGameDatatRoot::CDef &, unsigned __int64);
    CPOIGameDatatRoot();
private:
    const ::NRadEngine::CPOIGameDatatRoot & operator=(const ::NRadEngine::CPOIGameDatatRoot &);
public:
    static const ::NRadEngine::CPOIGameDatatRoot::CDef & Definition();
    unsigned int POIGameDataListValid() const;
    ::NRadEngine::CSymbol64 POIGameDataListType() const;
    const ::NRadEngine::CPOIGameDataList & POIGameDataList() const;
    ::NRadEngine::CPOIGameDataList & POIGameDataList();
    unsigned int POIGameDataListIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 POIGameDataListCount() const;
};
}
static_assert(sizeof(::NRadEngine::CPOIGameDatatRoot) == 16, "sizeof NRadEngine::CPOIGameDatatRoot");
static_assert(sizeof(::NRadEngine::CPOIGameDatatRoot::CDef) == 32, "sizeof NRadEngine::CPOIGameDatatRoot::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CPOIGameData::Type() { return RAD_SYM("POIGameData"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CPOIGameDataList::ClassName() { return RAD_SYM("CPOIGameDataList"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CPOIGameDataList::Type() { return RAD_SYM("POIGameDataList"); }
inline NRadEngine::CPOIGameDataList::CDef::CDef(CSymbol64 classname_, CSymbol64 type_) : CDynList::CDef(classname_, type_, CPOIGameData::Type()) {}
inline const NRadEngine::CPOIGameDataList::CDef &NRadEngine::CPOIGameDataList::Definition() {
    static CDef def(ClassName(), Type());
    return def;
}
inline const NRadEngine::CDynBase::CDef *NRadEngine::CPOIGameDataList::CDef::Parent() const { return &CDynList::Definition(); }
inline NRadEngine::CPOIGameDataList &NRadEngine::CPOIGameDatatRoot::POIGameDataList() {
    CPOIGameDataList *result = Get<CPOIGameDataList>(1);
    RAD_ASSERT(result != 0);
    return *result;
}
