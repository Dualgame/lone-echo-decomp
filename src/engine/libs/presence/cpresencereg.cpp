#include "presence/cpresencereg.h"
#include "presence/cpresencetagged.h"
#include "threading/cspinlocker.h"
#include "os/thread/csysthread.h"
#include "environment/cenvdata.h"

namespace NRadEngine {
void CPresenceReg::AssociateTag(CPresenceTagged *presence)
{
    CSpinLocker l_(lock, 0, 1);

    unsigned int tag = deadt;
    if (tag != (unsigned int)-1)
    {
        SPresenceEntry &entry = reg[tag];
        deadt = entry.next;
        entry.next = (unsigned int)-1;
        entry.presence = presence;
    }
    else
    {
        reg.Grow();
        tag = (unsigned int)reg.Last();
        SPresenceEntry &entry = reg[tag];
        entry.next = (unsigned int)-1;
        entry.presence = presence;
    }

    tag++;
    livec++;
    presence->tag = tag;
    presence->btag = (unsigned int)CSysThread::AtomicAddVariable32(&CEnvData<CPresenceReg, 0>::Instance()->btags, 1);
}
}

#include "engine/libs/presence/cpresencereg.h"
namespace NRadEngine {
void CPresenceReg::ReleaseTag(unsigned int tag, CPresenceTagged *presence) {
    --tag;
    CSpinLocker locker(lock, 0, 1);
    reg[tag].next = deadt;
    reg[tag].presence = 0;
    deadt = tag;
    --livec;
}
}
