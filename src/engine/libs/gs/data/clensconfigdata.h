#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLensMapDataList; }
namespace NRadEngine { class CLensMapData; }
namespace NRadEngine { class CLensConfigData; }
namespace NRadEngine { class CAssetNameArray; }
namespace NRadEngine {
class CLensMapData : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CRange focallength;
    ::NRadEngine::CSymbol64 lens;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CLensMapData::CDef & Definition();
    CLensMapData(const ::NRadEngine::CLensMapData::CDef &, unsigned short);
    CLensMapData();
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CLensMapData) == 16, "sizeof NRadEngine::CLensMapData");
static_assert(offsetof(::NRadEngine::CLensMapData, focallength) == 0, "offsetof NRadEngine::CLensMapData::focallength");
static_assert(offsetof(::NRadEngine::CLensMapData, lens) == 8, "offsetof NRadEngine::CLensMapData::lens");
static_assert(sizeof(::NRadEngine::CLensMapData::CDef) == 32, "sizeof NRadEngine::CLensMapData::CDef");
namespace NRadEngine {
class CLensMapDataList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CLensMapDataList(const ::NRadEngine::CLensMapDataList &);
public:
    CLensMapDataList(const ::NRadEngine::CLensMapDataList::CDef &, unsigned __int64);
    CLensMapDataList();
private:
    const ::NRadEngine::CLensMapDataList & operator=(const ::NRadEngine::CLensMapDataList &);
public:
    static const ::NRadEngine::CLensMapDataList::CDef & Definition();
    const ::NRadEngine::CLensMapData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CLensMapDataList) == 8, "sizeof NRadEngine::CLensMapDataList");
static_assert(sizeof(::NRadEngine::CLensMapDataList::CDef) == 40, "sizeof NRadEngine::CLensMapDataList::CDef");
namespace NRadEngine {
class CLensConfigData : public ::NRadEngine::CDynDataRoot {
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
    CLensConfigData(const ::NRadEngine::CLensConfigData &);
public:
    CLensConfigData(const ::NRadEngine::CLensConfigData::CDef &, unsigned __int64);
    CLensConfigData();
private:
    const ::NRadEngine::CLensConfigData & operator=(const ::NRadEngine::CLensConfigData &);
public:
    static const ::NRadEngine::CLensConfigData::CDef & Definition();
    unsigned int LensMapListValid() const;
    ::NRadEngine::CSymbol64 LensMapListType() const;
    const ::NRadEngine::CLensMapDataList & LensMapList() const;
    ::NRadEngine::CLensMapDataList & LensMapList();
    unsigned int LensMapListIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 LensMapListCount() const;
    unsigned int GameplayLensesValid() const;
    ::NRadEngine::CSymbol64 GameplayLensesType() const;
    const ::NRadEngine::CAssetNameArray & GameplayLenses() const;
    ::NRadEngine::CAssetNameArray & GameplayLenses();
    unsigned int GameplayLensesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 GameplayLensesCount() const;
    float coc;
    float cob;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CLensConfigData) == 24, "sizeof NRadEngine::CLensConfigData");
static_assert(offsetof(::NRadEngine::CLensConfigData, coc) == 16, "offsetof NRadEngine::CLensConfigData::coc");
static_assert(offsetof(::NRadEngine::CLensConfigData, cob) == 20, "offsetof NRadEngine::CLensConfigData::cob");
static_assert(sizeof(::NRadEngine::CLensConfigData::CDef) == 32, "sizeof NRadEngine::CLensConfigData::CDef");
