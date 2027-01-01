#pragma once
#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CEvent; class CPresenceTagged; class CEventParms; }
namespace NRadEngine {
class CEventReg {
public:
    ::NRadEngine::CKeyTableT<::NRadEngine::CKeyT<::NRadEngine::CSymbol64> > eventtable;
protected:
    ::NRadEngine::CEvent * EventCreate(::NRadEngine::CSymbol64);
    void EventAddTarget(::NRadEngine::CEvent *, ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    void EventRemoveTarget(::NRadEngine::CEvent *, ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    ::NRadEngine::CEvent * EventFind(::NRadEngine::CSymbol64);
public:
    CEventReg();
    virtual ~CEventReg();
    void SendEvent(::NRadEngine::CSymbol64, const ::NRadEngine::CEventParms &);
    void SendEvent(::NRadEngine::CSymbol64);
    void CreateEventTarget(::NRadEngine::CSymbol64, ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    void DeleteEventTarget(::NRadEngine::CSymbol64, ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    template <class T> void SendEvent(const T &);
};
}
static_assert(sizeof(::NRadEngine::CEventReg) == 64, "sizeof NRadEngine::CEventReg");
static_assert(offsetof(::NRadEngine::CEventReg, eventtable) == 8, "offsetof NRadEngine::CEventReg::eventtable");
template <class T> inline void NRadEngine::CEventReg::SendEvent(const T &event) {
    CEventParms parms(nullptr, &event, nullptr, nullptr);
    SendEvent(T::EventID(), parms);
}
