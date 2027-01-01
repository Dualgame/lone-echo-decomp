#include "game/cgamespaceinitfiber.h"
#include "nodes/clevel.h"
#include "nodes/cmodel.h"

#include "engine/libs/game/cgamespaceinitfiber.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
void CGameSpaceInitFiber::Run() {
    if (Failed())
        return;
    RAD_ASSERT(gamespace->CanAccessST());
    CDeferredMethodSetInvokeImmediate dmimmediatemode_(gamespace->MethodQueue());
    unsigned int success = 1;
    int err;
    if (flags.True(2))
        err = gamespace->LoadDynamicLevel(levelname, nodegraphs, *actordata, *cs, *csdata, archive);
    else
        err = gamespace->LoadLevel(levelname, options);
    if (err) {
        OutputError(err, NWriteLog::eError);
        SetFailed(1);
        success = 0;
    } else {
        do { do { if (err != 0) ProxyHandleError(err); } while (0); } while (0);
    }
    if (callback)
        callback(callbackcontext, gamespace, success);
}
}

namespace NRadEngine {

CLevelLoadOptions::CLevelLoadOptions() : transform() {
    flags.Clear(0x4);
    flags.Set(0xa8);
}

CGameSpaceInitFiber::CGameSpaceInitFiber()
    : gamespace(0), levelname(-1LL), loaderlevelname(-1LL), options(),
      callback(0), callbackcontext(0), timeslice(0.0f), flags(0) {}

}
