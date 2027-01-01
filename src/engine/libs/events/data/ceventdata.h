#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEventData; }
namespace NRadEngine { class CEventDataList; }
namespace NRadEngine {
class CEventData : public ::NRadEngine::CDynStruct {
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
    CEventData(const ::NRadEngine::CEventData &);
public:
    CEventData(const ::NRadEngine::CEventData::CDef &, unsigned __int64);
    CEventData();
private:
    const ::NRadEngine::CEventData & operator=(const ::NRadEngine::CEventData &);
public:
    static const CDef &CEventData::Definition()
    {
        static CDef def;
        return def;
    }
    static ::NRadEngine::CSymbol64 EventID();
    ::NRadEngine::CSymbol64 id;
    ::NRadEngine::CSymbol64 dagpath;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CEventData) == 24, "sizeof NRadEngine::CEventData");
static_assert(offsetof(::NRadEngine::CEventData, id) == 8, "offsetof NRadEngine::CEventData::id");
static_assert(offsetof(::NRadEngine::CEventData, dagpath) == 16, "offsetof NRadEngine::CEventData::dagpath");
static_assert(sizeof(::NRadEngine::CEventData::CDef) == 32, "sizeof NRadEngine::CEventData::CDef");
namespace NRadEngine {
class CEventDataList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CEventDataList(const ::NRadEngine::CEventDataList &);
public:
    CEventDataList(const ::NRadEngine::CEventDataList::CDef &, unsigned __int64);
    CEventDataList();
private:
    const ::NRadEngine::CEventDataList & operator=(const ::NRadEngine::CEventDataList &);
public:
    static const ::NRadEngine::CEventDataList::CDef & Definition();
    const ::NRadEngine::CEventData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CEventDataList) == 8, "sizeof NRadEngine::CEventDataList");
static_assert(sizeof(::NRadEngine::CEventDataList::CDef) == 40, "sizeof NRadEngine::CEventDataList::CDef");

inline NRadEngine::CEventData::CEventData(const CDef &def, unsigned __int64 size) : CDynStruct(def, size) { Initialize(); }
inline void NRadEngine::CEventData::Initialize() { dagpath = kEmptySymbol; }

inline NRadEngine::CEventData::CDef::CDef() : CDynStruct::CDef(CEventData::ClassName(), CEventData::Type()) {}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CEventData::CDef::IsValidType(unsigned __int64 varname, CSymbol64 vartype) const {
    return CDynStruct::Definition().IsValidType(varname, vartype);
}
}

namespace NRadEngine {
inline unsigned __int64 CEventData::CDef::Count() const { return 0; }
inline const ::NRadEngine::CDynBase::CDef *CEventData::CDef::Parent() const { return &CDynStruct::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CEventData::ClassName() { return RAD_SYM("CEventData"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CEventData::Type() { return RAD_SYM("Event"); }
