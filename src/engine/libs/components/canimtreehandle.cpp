#include "components/canimtreehandle.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
CAnimTreeHandle::CAnimTreeHandle(const CPresenceTaggedInit &init) : CPresenceTagged(init), tree(0), refcount(0), poolidx((unsigned __int64)-1), condemned(0), padding(0) {
}
}

namespace NRadEngine {
unsigned int CAnimTreeHandle::Valid() const { return tree.Valid() && anim.Valid(); }
}

namespace NRadEngine {
void CAnimTreeHandle::AddReference() {
    if (CSysThread::AtomicIncrementVariable64(&refcount) == 0 && condemned && anim.Valid()) {
        anim.ComponentSystem<CAnimationCS>()->DeferredRestoreAnimTreeHandle(anim.Component(), this);
        condemned = 0;
    }
}
}

namespace NRadEngine {
void CAnimTreeHandle::RemoveReference() {
    const __int64 count = CSysThread::AtomicDecrementVariable64(&refcount);
    RAD_ASSERT(refcount >= 0);
    if (count == 1 && anim.Valid()) {
        condemned = 1;
        anim.ComponentSystem<CAnimationCS>()->DeferredCondemnAnimTreeHandle(anim.Component(), key);
    }
}
}
