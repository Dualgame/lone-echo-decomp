#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/events/data/ceventdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchiveUnloadingEventData; }
namespace NRadEngine {
class CArchiveUnloadingEventData : public ::NRadEngine::CEventData {
public:
    class CDef : public ::NRadEngine::CEventData::CDef {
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
    CArchiveUnloadingEventData(const ::NRadEngine::CArchiveUnloadingEventData &);
public:
    CArchiveUnloadingEventData(const ::NRadEngine::CArchiveUnloadingEventData::CDef &, unsigned __int64);
    CArchiveUnloadingEventData();
private:
    const ::NRadEngine::CArchiveUnloadingEventData & operator=(const ::NRadEngine::CArchiveUnloadingEventData &);
public:
    static const CDef &CArchiveUnloadingEventData::Definition()
    {
        static CDef def;
        return def;
    }
    static ::NRadEngine::CSymbol64 EventID();
    ::NRadEngine::CSymbol64 archivename;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CArchiveUnloadingEventData) == 32, "sizeof NRadEngine::CArchiveUnloadingEventData");
static_assert(offsetof(::NRadEngine::CArchiveUnloadingEventData, archivename) == 24, "offsetof NRadEngine::CArchiveUnloadingEventData::archivename");
static_assert(sizeof(::NRadEngine::CArchiveUnloadingEventData::CDef) == 32, "sizeof NRadEngine::CArchiveUnloadingEventData::CDef");

inline NRadEngine::CArchiveUnloadingEventData::CArchiveUnloadingEventData() : CEventData(Definition(), 0) { Initialize(); }
inline void NRadEngine::CArchiveUnloadingEventData::Initialize() { archivename = kEmptySymbol; }

namespace NRadEngine {
inline CEventData::CDef::CDef(CSymbol64 name, CSymbol64 type) : CDynStruct::CDef(name, type) {}
inline CArchiveUnloadingEventData::CDef::CDef() : CEventData::CDef(CArchiveUnloadingEventData::ClassName(), CArchiveUnloadingEventData::Type()) {}

}

namespace NRadEngine {
inline unsigned __int64 CArchiveUnloadingEventData::CDef::Count() const { return 0; }
inline unsigned int CArchiveUnloadingEventData::CDef::IsValidType(unsigned __int64 varname, CSymbol64 vartype) const { return CEventData::Definition().IsValidType(varname, vartype); }
inline const ::NRadEngine::CDynBase::CDef *CArchiveUnloadingEventData::CDef::Parent() const { return &CEventData::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CArchiveUnloadingEventData::ClassName() { return RAD_SYM("CArchiveUnloadingEventData"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CArchiveUnloadingEventData::EventID() { return ::NRadEngine::CArchiveUnloadingEventData::Type(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CArchiveUnloadingEventData::Type() { return RAD_SYM("ArchiveUnloading"); }
