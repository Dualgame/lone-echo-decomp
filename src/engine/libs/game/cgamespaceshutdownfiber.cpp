#include "game/cgamespaceshutdownfiber.h"
#include "essentials/callocator.h"
#include "essentials/callocatorselect.h"
#include "threading/cdeferredmethodqueue.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "game/cncagamespace.h"

namespace NRadEngine {
void CGameSpaceShutdownFiber::Run() {
    CAllocator *alloc = gamespace->Allocator();
    {
        CAllocatorSelect as_(alloc);

        CDeferredMethodSetInvokeImmediate dmimmediatemode_(gamespace->MethodQueue());

        gamespace->Shutdown();

        {
            CAllocator &old___ = CMemoryContext::Current();
            CMemoryContext::SetCurrent(alloc);
            alloc->Free(CMemory::Destruct(gamespace));
            CMemoryContext::SetCurrent(&old___);
        }

        if (callback)
            callback(callbackcontext, levelname);
    }

    {
        CAllocator &old___ = CMemoryContext::Current();
        CMemoryContext::SetCurrent(&CMemoryContext::Current());
        CAllocator &ad_ = CMemoryContext::Current();
        ad_.Free(CMemory::Destruct(alloc));
        CMemoryContext::SetCurrent(&old___);
    }
}
}

#include "engine/libs/game/cgamespaceshutdownfiber.h"
namespace NRadEngine {
CGameSpaceShutdownFiber::CGameSpaceShutdownFiber() : gamespace(0), timeslice(0.0f), callback(0), callbackcontext(0) {}
}
