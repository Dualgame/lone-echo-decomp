#include "engine/libs/events/cevent.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/physics/phevents.h"

namespace NRadEngine {
CEventParms::CEventParms(const SPhRegionEventRecord *p, const CEventData *d, CPresenceTagged *a, CLevel *l) : activator(a), physevent(p), data(d), level(l), _pad(0) {
    if (!physevent)
        type = (EType)0;
    else
        type = (EType)(physevent->type == SPhRegionEventRecord::eExit ? 2 : 1);
}
}

namespace NRadEngine {
void CEvent::AddTarget(const CTarget &t, CSymbol64 context) { targets.Grow(CEventTarget(t, context)); }
}

namespace NRadEngine {
void CEvent::RemoveTarget(const CTarget &t, CSymbol64 context) {
    for (unsigned __int64 i = 0; i < targets.Used(); ++i) {
        if (targets[i].target == t && (context == kEmptySymbol || targets[i].context == context)) {
            if (i != targets.Used() - 1)
                targets[i] = targets[targets.Used() - 1];
            targets.RemoveLast();
            --i;
        }
    }
}
}

namespace NRadEngine {
void CEvent::Send(const CEventParms &parms) {
    for (unsigned __int64 i = targets.Used(); i > 0;) {
        --i;
        CPresenceTagged *p = targets[i].target.Target_();
        if (p)
            p->Event(*this, parms, targets[i].context);
    }
}
}
namespace NRadEngine {
}
namespace NRadEngine {

}

namespace NRadEngine {
CEvent::CEvent(const CPresenceInit &init) : CKeyT<CSymbol64>(init) {
    targets.SetExpansion(1);
}
}

namespace NRadEngine {
CEvent::~CEvent() {
    targets.RemoveAll();
    targets.Optimize();
}
}
