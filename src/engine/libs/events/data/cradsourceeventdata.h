#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/events/data/ceventdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CRadSourceEvent; }
namespace NRadEngine { class CConnectionArray; }
namespace NRadEngine { class CRadSourceEventList; }
namespace NRadEngine {
class CRadSourceEvent : public ::NRadEngine::CEventData {
public:
    class CDef : public ::NRadEngine::CEventData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CFlagsT<unsigned int,1> typeflags;
    ::NRadEngine::SPad<4> pad0;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CRadSourceEvent(const ::NRadEngine::CRadSourceEvent &);
public:
    CRadSourceEvent(const ::NRadEngine::CRadSourceEvent::CDef &, unsigned __int64);
    CRadSourceEvent();
private:
    const ::NRadEngine::CRadSourceEvent & operator=(const ::NRadEngine::CRadSourceEvent &);
public:
    static const ::NRadEngine::CRadSourceEvent::CDef & Definition();
    unsigned int ConnectionArrayValid() const;
    ::NRadEngine::CSymbol64 ConnectionArrayType() const;
    const ::NRadEngine::CConnectionArray & ConnectionArray() const;
    ::NRadEngine::CConnectionArray & ConnectionArray();
    unsigned int ConnectionArrayIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 ConnectionArrayCount() const;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CRadSourceEvent) == 40, "sizeof NRadEngine::CRadSourceEvent");
static_assert(offsetof(::NRadEngine::CRadSourceEvent, type) == 24, "offsetof NRadEngine::CRadSourceEvent::type");
static_assert(offsetof(::NRadEngine::CRadSourceEvent, typeflags) == 32, "offsetof NRadEngine::CRadSourceEvent::typeflags");
static_assert(offsetof(::NRadEngine::CRadSourceEvent, pad0) == 36, "offsetof NRadEngine::CRadSourceEvent::pad0");
static_assert(sizeof(::NRadEngine::CRadSourceEvent::CDef) == 32, "sizeof NRadEngine::CRadSourceEvent::CDef");
namespace NRadEngine {
class CRadSourceEventList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CRadSourceEventList(const ::NRadEngine::CRadSourceEventList &);
public:
    CRadSourceEventList(const ::NRadEngine::CRadSourceEventList::CDef &, unsigned __int64);
    CRadSourceEventList();
private:
    const ::NRadEngine::CRadSourceEventList & operator=(const ::NRadEngine::CRadSourceEventList &);
public:
    static const ::NRadEngine::CRadSourceEventList::CDef & Definition();
    const ::NRadEngine::CRadSourceEvent & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CRadSourceEventList) == 8, "sizeof NRadEngine::CRadSourceEventList");
static_assert(sizeof(::NRadEngine::CRadSourceEventList::CDef) == 40, "sizeof NRadEngine::CRadSourceEventList::CDef");
