#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/events/data/ceventdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEnterExitEventData; }
namespace NRadEngine {
class CEnterExitEventData : public ::NRadEngine::CEventData {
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
    CEnterExitEventData(const ::NRadEngine::CEnterExitEventData &);
public:
    CEnterExitEventData(const ::NRadEngine::CEnterExitEventData::CDef &, unsigned __int64);
    CEnterExitEventData();
private:
    const ::NRadEngine::CEnterExitEventData & operator=(const ::NRadEngine::CEnterExitEventData &);
public:
    static const ::NRadEngine::CEnterExitEventData::CDef & Definition();
    static ::NRadEngine::CSymbol64 EventID();
    ::NRadEngine::CSymbol64 enter;
    ::NRadEngine::CSymbol64 exit;
};
}
static_assert(sizeof(::NRadEngine::CEnterExitEventData) == 40, "sizeof NRadEngine::CEnterExitEventData");
static_assert(offsetof(::NRadEngine::CEnterExitEventData, enter) == 24, "offsetof NRadEngine::CEnterExitEventData::enter");
static_assert(offsetof(::NRadEngine::CEnterExitEventData, exit) == 32, "offsetof NRadEngine::CEnterExitEventData::exit");
static_assert(sizeof(::NRadEngine::CEnterExitEventData::CDef) == 32, "sizeof NRadEngine::CEnterExitEventData::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CEnterExitEventData::Type() { return RAD_SYM("EnterExitEvent"); }
