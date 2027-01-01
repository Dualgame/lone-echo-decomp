#include "engine/libs/essentials/inspect.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
CLinkedList<CPresence> CPresence::deathl;
}

#include "presence/cpresence.h"
#include "threading/cspinlocker.h"
namespace NRadEngine {
static __declspec(align(64)) CSpinLock condemnlock;
void CPresence::Condemn() {
    CSpinLocker slock_(condemnlock, 0, 1);
    deathl.InsertAtEnd(this);
}
}

#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "profile/ctimer.h"
namespace NRadEngine {
void CPresence::ProcessDeathLists(unsigned __int64 maxmic) {
    CProfileTimer timer;
    timer.Save();
    CPresence *iterator = deathl.Head();
    while (iterator) {
        CAllocatorSelect s_(iterator->mspace);
        RAD_DELETE(iterator);
        iterator = deathl.Head();
        if (timer.DeltaAsMicroSeconds() > maxmic)
            break;
    }
}
}

#include "engine/libs/multicore/ctaskkernel.h"
namespace NRadEngine {
TTaskGroup deathlisttask;
}
