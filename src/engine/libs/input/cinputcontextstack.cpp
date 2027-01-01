#include <new>
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "components/cactordataresource.h"
#include "components/ccomponentspaceresource.h"
#include "animation/canimsetresource.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/io/serializers.h"
#include "game/resource/cradsourceresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include "essentials/callocatorselect.h"
#include "containers/cfixedtable.h"
#include "input/cinputbinding.h"
#include "input/cinputcontextstack.h"
#include "numerics/cmath.h"
#include "containers/cmemparms.h"
#include "essentials/cmemory.h"
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "presence/cpresencetagged.h"
#include "input/cinputcontext.h"
#include "engine/libs/presence/ccachedtarget.h"
#include "engine/libs/presence/cpresencereg.h"

namespace NRadEngine {
void CInputContextStack::ButtonPassThroughToDepth(const CFixedTable<CInputBinding, 32> &bindings, __int64 depth, unsigned int &passthrough) const
{
    passthrough = 1;
    ++depth;
    const __int64 numcontexts = contextstack.Used();
    for (; depth < numcontexts; ++depth) {
        const CCachedTarget<CInputContext> &target = contextstack[depth];
        if (target.Valid()) {
            unsigned int found = 0;
            const CInputContext *context = target.Instance();
            const unsigned __int64 numbuttons = context->ButtonStatusCount();
            const unsigned __int64 numbindings = bindings.Used();
            for (unsigned __int64 i = 0; i < numbindings; ++i) {
                for (unsigned __int64 j = 0; j < numbuttons; ++j) {
                    unsigned __int64 deviceidx, inputid;
                    context->ButtonStatusInfo(j, deviceidx, inputid);
                    if (bindings[i].input == inputid) {
                        found = 1;
                        if (!context->IsPassThrough()) {
                            passthrough = 0;
                            return;
                        }
                    }
                }
            }
            if (!found && context->IsPassThrough()) {
                passthrough = 0;
                return;
            }
        }
    }
}
}

namespace NRadEngine {
void CInputContextStack::InitializeContextAtDepth(__int64 depth)
{
    CCachedTarget<CInputContext> &target = contextstack[depth];
    if (target.Valid()) {
        CInputContext *context = target.Instance();
        const unsigned __int64 numbuttons = context->ButtonStatusCount();
        CFixedTable<CInputBinding, 32> bindings;
        bindings.SetUsed(1);
        for (unsigned __int64 i = 0; i < numbuttons; ++i) {
            unsigned __int64 deviceidx, inputid;
            context->ButtonStatusInfo(i, deviceidx, inputid);
            bindings[0] = CInputBinding(inputid, deviceidx);
            unsigned int passthrough = 1;
            ButtonPassThroughToDepth(bindings, depth, passthrough);
            context->SetButtonReadStatus(i, passthrough);
        }
    }
}
}

namespace NRadEngine {
void CInputContextStack::InitializeStack()
{
    for (__int64 i = contextstack.Used() - 1; i >= 0; --i)
        InitializeContextAtDepth(i);
}
}

namespace NRadEngine {

typedef CCachedTarget<CInputContext> CInputContextTarget_;

void CInputContextStack::Setup(const CMemParmsT<unsigned __int64> &parms)
{
    contextstack.Setup(parms, 0);
}

void CInputContextStack::PushContext(CInputContext *context)
{
    if (!context)
        return;
    context->SetInStack(1);
    CInputContextTarget_ input(context);
    contextstack.Grow(input);
    InitializeStack();
}

}
namespace NRadEngine {
void CInputContextStack::PopContext(CInputContext *context) {
    unsigned int reinitstack = 0;
    for (unsigned __int64 i = 0; i < contextstack.Used(); ++i) {
        const CCachedTarget<CInputContext> &stackcontext = contextstack[i];
        RAD_ASSERT(stackcontext.Valid());
        if (!stackcontext.Valid()) {
            contextstack.Remove(i--, 1);
            reinitstack = 1;
            continue;
        }
        if (stackcontext.Instance() == context) {
            context->SetInStack(0);
            contextstack.Remove(i, 1);
            reinitstack = 1;
            break;
        }
    }
    if (reinitstack)
        InitializeStack();
}
}
namespace NRadEngine {

unsigned int CInputContextStack::CanReadValue(CInputContext *context, const CFixedTable<CInputBinding, 32> &bindings) const
{
    if (!contextstack.Used())
        return 1;
    if (context && (context->flags.flags[0] & 1)) {
        for (unsigned __int64 i = 0; i < bindings.Used(); i++) {
            if (!context->CanRead(bindings[i].deviceidx, bindings[i].input))
                return 0;
        }
        return 1;
    }
    unsigned int passthrough = 1;
    ButtonPassThroughToDepth(bindings, -1, passthrough);
    return passthrough;
}

}
