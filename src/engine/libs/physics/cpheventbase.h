#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CPresence; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CPhEventBase : public ::NRadEngine::CPhItem {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 events;
    unsigned int eventd;
    unsigned int pad_;
    ::NRadEngine::CPresence * context;
    CPhEventBase(::NRadEngine::CSymbol64);
    void Destruct_();
    ::NRadEngine::CPresence * Context() const;
    void SetContext(::NRadEngine::CPresence *);
    ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CSymbol64 EventSymbol() const;
    unsigned int EventData() const;
    void SetName(::NRadEngine::CSymbol64);
    void SetEventSymbol(::NRadEngine::CSymbol64);
    void SetEventData(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhEventBase) == 88, "sizeof NRadEngine::CPhEventBase");
static_assert(offsetof(::NRadEngine::CPhEventBase, name) == 56, "offsetof NRadEngine::CPhEventBase::name");
static_assert(offsetof(::NRadEngine::CPhEventBase, events) == 64, "offsetof NRadEngine::CPhEventBase::events");
static_assert(offsetof(::NRadEngine::CPhEventBase, eventd) == 72, "offsetof NRadEngine::CPhEventBase::eventd");
static_assert(offsetof(::NRadEngine::CPhEventBase, pad_) == 76, "offsetof NRadEngine::CPhEventBase::pad_");
static_assert(offsetof(::NRadEngine::CPhEventBase, context) == 80, "offsetof NRadEngine::CPhEventBase::context");

namespace NRadEngine {
inline void CPhEventBase::Destruct_() {
    context = 0;
    CPhItem::Destruct_();
}
}

namespace NRadEngine {
inline CPhEventBase::CPhEventBase(CSymbol64 type) : CPhItem(type), events(kEmptySymbol), eventd(0), context(0) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CPresence * NRadEngine::CPhEventBase::Context() const { return context; }
inline unsigned int NRadEngine::CPhEventBase::EventData() const { return eventd; }
inline ::NRadEngine::CSymbol64 NRadEngine::CPhEventBase::EventSymbol() const { return events; }
inline void NRadEngine::CPhEventBase::SetContext(::NRadEngine::CPresence *a0) { context = a0; }
inline void NRadEngine::CPhEventBase::SetEventData(unsigned int a0) { eventd = a0; }
inline void NRadEngine::CPhEventBase::SetEventSymbol(::NRadEngine::CSymbol64 a0) { events = a0; }
inline void NRadEngine::CPhEventBase::SetName(::NRadEngine::CSymbol64 a0) { name = a0; }
