#include "audio/caudioinputcallbackregistry.h"
#include "containers/cmap.h"
#include "containers/csimplekeytable.h"
#include "threading/cspinlocker.h"
#include "threading/cspinlockptr.h"

namespace NRadEngine {
void CAudioInputCallbackRegistry::Register(unsigned int id, const CAudioInputCallback &cb, const SAudioInputFormat &format)
{
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 idx;
    callbacks.FindKey(id, idx);
    callbacks.AddKeyAtIndex(id, cb, idx);
    formats.AddKeyAtIndex(id, format, idx);
    ready.AddKeyAtIndex(id, 0, idx);
}
}
namespace NRadEngine {
void CAudioInputCallbackRegistry::Unregister(unsigned int id)
{
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 idx;
    if (!callbacks.FindKey(id, idx))
        return;
    callbacks.RemoveKeyAt(idx);
    formats.RemoveKeyAt(idx);
    ready.RemoveKeyAt(idx);
}
}

namespace NRadEngine {
const CAudioInputCallback *CAudioInputCallbackRegistry::Callback(unsigned int id) const
{
    unsigned __int64 index = callbacks.FindKey(id);
    if (index != (unsigned __int64)-1)
        return &callbacks.GetValue(index);
    return 0;
}
}

namespace NRadEngine {
const SAudioInputFormat *CAudioInputCallbackRegistry::Format(unsigned int id) const
{
    unsigned __int64 index = formats.FindKey(id);
    if (index != (unsigned __int64)-1)
        return &formats.GetValue(index);
    return 0;
}
}

namespace NRadEngine {
unsigned int CAudioInputCallbackRegistry::Ready(unsigned int id) const
{
    const unsigned __int64 at = ready.FindKey(id);
    if (at != (unsigned __int64)-1)
        return ready.GetValue(at);
    return 0;
}
}

namespace NRadEngine {
void CAudioInputCallbackRegistry::SetReady(unsigned int id) {
    const unsigned __int64 at = ready.FindKey(id);
    ready.GetValue(at) = 1;
}
}
