#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInputActionData; }
namespace NRadEngine { class CInputBindingData; }
namespace NRadEngine { class CInputBindingList; }
namespace NRadEngine { class CInputActionList; }
namespace NRadEngine { template <class T0> class CDynTarget; }
namespace NRadEngine {
class CInputBindingData : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CInputBindingData::CDef & Definition();
    CInputBindingData(const ::NRadEngine::CInputBindingData::CDef &, unsigned short);
    CInputBindingData();
    ::NRadEngine::CSymbol64 devicetype;
    ::NRadEngine::CSymbol64 devicename;
    ::NRadEngine::CSymbol64 input;
};
}
static_assert(sizeof(::NRadEngine::CInputBindingData) == 24, "sizeof NRadEngine::CInputBindingData");
static_assert(offsetof(::NRadEngine::CInputBindingData, devicetype) == 0, "offsetof NRadEngine::CInputBindingData::devicetype");
static_assert(offsetof(::NRadEngine::CInputBindingData, devicename) == 8, "offsetof NRadEngine::CInputBindingData::devicename");
static_assert(offsetof(::NRadEngine::CInputBindingData, input) == 16, "offsetof NRadEngine::CInputBindingData::input");
static_assert(sizeof(::NRadEngine::CInputBindingData::CDef) == 32, "sizeof NRadEngine::CInputBindingData::CDef");
namespace NRadEngine {
class CInputActionData : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CInputActionData(const ::NRadEngine::CInputActionData &);
public:
    CInputActionData(const ::NRadEngine::CInputActionData::CDef &, unsigned __int64);
    CInputActionData();
private:
    const ::NRadEngine::CInputActionData & operator=(const ::NRadEngine::CInputActionData &);
public:
    static const ::NRadEngine::CInputActionData::CDef & Definition();
    const ::NRadEngine::CInputBindingData & operator[](unsigned __int64) const;
    ::NRadEngine::CInputBindingData & operator[](unsigned __int64);
    ::NRadEngine::CSymbol64 action;
    unsigned int holdtime;
    ::NRadEngine::CRange valuerange;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int UseRange() const;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CInputActionData) == 40, "sizeof NRadEngine::CInputActionData");
static_assert(offsetof(::NRadEngine::CInputActionData, action) == 16, "offsetof NRadEngine::CInputActionData::action");
static_assert(offsetof(::NRadEngine::CInputActionData, holdtime) == 24, "offsetof NRadEngine::CInputActionData::holdtime");
static_assert(offsetof(::NRadEngine::CInputActionData, valuerange) == 28, "offsetof NRadEngine::CInputActionData::valuerange");
static_assert(offsetof(::NRadEngine::CInputActionData, flags) == 36, "offsetof NRadEngine::CInputActionData::flags");
static_assert(sizeof(::NRadEngine::CInputActionData::CDef) == 48, "sizeof NRadEngine::CInputActionData::CDef");
namespace NRadEngine {
class CInputBindingList : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CInputBindingList(const ::NRadEngine::CInputBindingList &);
public:
    CInputBindingList(const ::NRadEngine::CInputBindingList::CDef &, unsigned __int64);
    CInputBindingList();
private:
    const ::NRadEngine::CInputBindingList & operator=(const ::NRadEngine::CInputBindingList &);
public:
    static const ::NRadEngine::CInputBindingList::CDef & Definition();
    const ::NRadEngine::CInputBindingData & operator[](unsigned __int64) const;
    ::NRadEngine::CInputBindingData & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CInputBindingList) == 16, "sizeof NRadEngine::CInputBindingList");
static_assert(sizeof(::NRadEngine::CInputBindingList::CDef) == 48, "sizeof NRadEngine::CInputBindingList::CDef");
namespace NRadEngine {
class CInputActionList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CInputActionList(const ::NRadEngine::CInputActionList &);
public:
    CInputActionList(const ::NRadEngine::CInputActionList::CDef &, unsigned __int64);
    CInputActionList();
private:
    const ::NRadEngine::CInputActionList & operator=(const ::NRadEngine::CInputActionList &);
public:
    static const ::NRadEngine::CInputActionList::CDef & Definition();
    const ::NRadEngine::CInputActionData & operator[](unsigned __int64) const;
    static __int64 Compare(const ::NRadEngine::CInputActionData &, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::CInputActionData &, const ::NRadEngine::CInputActionData &);
    void Sort();
    unsigned __int64 IndexOf(::NRadEngine::CSymbol64) const;
    unsigned int InsertIndex(::NRadEngine::CSymbol64, unsigned __int64 &) const;
    const ::NRadEngine::CInputActionData * Find(::NRadEngine::CSymbol64) const;
    unsigned int Find(const ::NRadEngine::CInputActionData * &, ::NRadEngine::CSymbol64) const;
    unsigned int Find(::NRadEngine::CDynTarget<::NRadEngine::CInputActionData> &, ::NRadEngine::CSymbol64);
    unsigned int FindOrAdd(::NRadEngine::CDynTarget<::NRadEngine::CInputActionData> &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CInputActionList) == 8, "sizeof NRadEngine::CInputActionList");
static_assert(sizeof(::NRadEngine::CInputActionList::CDef) == 40, "sizeof NRadEngine::CInputActionList::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CInputActionData::ClassName() { return RAD_SYM("CInputActionData"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CInputActionData::Type() { return RAD_SYM("InputAction"); }
inline unsigned int NRadEngine::CInputActionData::UseRange() const { return flags.True(1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CInputBindingData::Type() { return RAD_SYM("InputBinding"); }
inline NRadEngine::CInputActionData::CDef::CDef(CSymbol64 classname_, CSymbol64 type_, CSymbol64 contains_, unsigned __int64 itemsize_) : CDynArray::CDef(classname_, type_, contains_, itemsize_) {
    for (unsigned __int64 i = 0; i < sizeof(pad); ++i)
        pad[i] = 0;
}
inline const NRadEngine::CInputActionData::CDef &NRadEngine::CInputActionData::Definition() {
    static CDef def(ClassName(), Type(), CInputBindingData::Type(), sizeof(CInputBindingData));
    return def;
}
inline const NRadEngine::CDynBase::CDef *NRadEngine::CInputActionData::CDef::Parent() const { return &CDynArray::Definition(); }
inline const NRadEngine::CInputBindingData &NRadEngine::CInputActionData::operator[](unsigned __int64 i) const {
    const CInputBindingData *result = (const CInputBindingData *)Get(i);
    RAD_ASSERT(result != 0);
    return *result;
}
inline const NRadEngine::CInputActionData &NRadEngine::CInputActionList::operator[](unsigned __int64 i) const {
    const CInputActionData *result = Get<CInputActionData>(i);
    RAD_ASSERT(result != 0);
    return *result;
}
