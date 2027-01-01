#include "events/ceventreg.h"
#include "events/cevent.h"
#include "presence/cpresencetagged.h"
#include "essentials/csymbol64.h"
#include "presence/ctarget.h"
#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/events/data/centerexiteventdata.h"
#include "engine/libs/events/data/cradsourceenterexiteventdata.h"

namespace NRadEngine {
CEvent *CEventReg::EventCreate(CSymbol64 eventid)
{
    RAD_ASSERT(eventid != (__int64)-1);
    CSystemAllocatorSelect select;
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = eventtable.FindKey(eventid, index);
    if (found)
        return static_cast<CEvent *>(eventtable.GetKey(index));
    CEvent *event = RAD_NEW(CEvent)(CEvent::DefaultInit());
    eventtable.AddKeyByIndex(eventid, event, index);
    return event;
}
}

namespace NRadEngine {
void CEventReg::EventAddTarget(CEvent *event, CPresenceTagged *target, CSymbol64 context)
{
    event->AddTarget(CTarget(target), context);
}
}

namespace NRadEngine {
void CEventReg::EventRemoveTarget(CEvent *event, CPresenceTagged *target, CSymbol64 context)
{
    event->RemoveTarget(CTarget(target), context);
}
}

namespace NRadEngine {
inline CEvent *CEventReg::EventFind(CSymbol64 event) {
    const unsigned __int64 evix = eventtable.FindKey(event);
    if (evix != (unsigned __int64)-1)
        return static_cast<CEvent *>(eventtable.GetKey(evix));
    return 0;
}
}

namespace NRadEngine {
CEventReg::CEventReg() : eventtable(CMemParmsT<unsigned __int64>(0, 64)) {
}
}

namespace NRadEngine {
CEventReg::~CEventReg() { eventtable.RemoveAllKeys(1); }
}

namespace NRadEngine {
void CEventReg::SendEvent(CSymbol64 eventid, const CEventParms &parms)
{
    if (eventid == kEmptySymbol)
        return;
    if (eventid == CEnterExitEventData::Type() || eventid == CRadSourceEnterExitEvent::Type()) {
        CSymbol64 enter = kEmptySymbol;
        CSymbol64 exit = kEmptySymbol;
        if (eventid == CEnterExitEventData::Type()) {
            const CEnterExitEventData *data = static_cast<const CEnterExitEventData *>(parms.data);
            enter = data->enter;
            exit = data->exit;
        } else {
            const CRadSourceEnterExitEvent *data = static_cast<const CRadSourceEnterExitEvent *>(parms.data);
            enter = data->enter;
            exit = data->exit;
        }
        if (parms.type == CEventParms::eEnter) {
            if (enter != kEmptySymbol)
                SendEvent(enter, parms);
        } else if (parms.type == CEventParms::eExit) {
            if (exit != kEmptySymbol)
                SendEvent(exit, parms);
        }
    } else {
        unsigned __int64 index = eventtable.FindKey(eventid);
        if (index != (unsigned __int64)-1) {
            CEvent *event = static_cast<CEvent *>(eventtable.GetKey(index));
            if (event)
                event->Send(parms);
        }
    }
}
}

namespace NRadEngine {
void CEventReg::CreateEventTarget(CSymbol64 event, CPresenceTagged *target, CSymbol64 context) {
    if (event == kEmptySymbol || !target)
        return;
    CEvent *evt = EventCreate(event);
    EventAddTarget(evt, target, context);
}
}

namespace NRadEngine {
void CEventReg::DeleteEventTarget(CSymbol64 event, CPresenceTagged *target, CSymbol64 context) {
    if (event == kEmptySymbol || !target)
        return;
    CEvent *evt = EventFind(event);
    if (!evt)
        return;
    EventRemoveTarget(evt, target, context);
}
}
