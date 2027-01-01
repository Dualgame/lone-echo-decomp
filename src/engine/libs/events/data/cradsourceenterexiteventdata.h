#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/events/data/cradsourceeventdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CRadSourceEnterExitEvent; }
namespace NRadEngine {
class CRadSourceEnterExitEvent : public ::NRadEngine::CRadSourceEvent {
public:
    class CDef : public ::NRadEngine::CRadSourceEvent::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    ::NRadEngine::CSymbol64 enter;
    ::NRadEngine::CSymbol64 exit;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CRadSourceEnterExitEvent(const ::NRadEngine::CRadSourceEnterExitEvent &);
public:
    CRadSourceEnterExitEvent(const ::NRadEngine::CRadSourceEnterExitEvent::CDef &, unsigned __int64);
    CRadSourceEnterExitEvent();
private:
    const ::NRadEngine::CRadSourceEnterExitEvent & operator=(const ::NRadEngine::CRadSourceEnterExitEvent &);
public:
    static const ::NRadEngine::CRadSourceEnterExitEvent::CDef & Definition();
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CRadSourceEnterExitEvent) == 56, "sizeof NRadEngine::CRadSourceEnterExitEvent");
static_assert(offsetof(::NRadEngine::CRadSourceEnterExitEvent, enter) == 40, "offsetof NRadEngine::CRadSourceEnterExitEvent::enter");
static_assert(offsetof(::NRadEngine::CRadSourceEnterExitEvent, exit) == 48, "offsetof NRadEngine::CRadSourceEnterExitEvent::exit");
static_assert(sizeof(::NRadEngine::CRadSourceEnterExitEvent::CDef) == 32, "sizeof NRadEngine::CRadSourceEnterExitEvent::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CRadSourceEnterExitEvent::Type() { return RAD_SYM("RadSourceEnterExitEvent"); }
