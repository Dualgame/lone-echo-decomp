#include <new>
#include "numerics/cmath.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "essentials/cmemory.h"
#include "os/input/csysinputcallbackregistry.h"

namespace NRadEngine {

CSysInputCallbackRegistry::CSysInputCallbackRegistry()
{
    for (int i = 0; i < eInputDeviceTypeCount; ++i)
        devicecallbacks.Insert(devicecallbacks.Used(), RAD_NEW(CTable<SInputCallbackEntry>), 1);
}

CSysInputCallbackRegistry::~CSysInputCallbackRegistry()
{
    for (__int64 i = devicecallbacks.Used() - 1; i > -1; --i)
        RAD_DELETE(devicecallbacks[i]);
}

void CSysInputCallbackRegistry::SendCallback(SInputCallbackInfo &cbinfo) const
{
    CTable<SInputCallbackEntry> &cbtable = *devicecallbacks[cbinfo.devicetype];
    for (unsigned __int64 i = 0; i < cbtable.Used(); ++i) {
        SInputCallbackEntry cbentry = cbtable[i];
        if (cbentry.port == cbinfo.port) {
            cbinfo.context = cbentry.context;
            cbentry.cb(cbinfo);
        }
    }
}

void CSysInputCallbackRegistry::AddCallback(void (*callback)(const SInputCallbackInfo &), SInputCallbackInfo &info)
{
    CTable<SInputCallbackEntry> &cbtable = *devicecallbacks[info.devicetype];
    SInputCallbackEntry cbentry;
    cbentry.cb = callback;
    cbentry.port = info.port;
    cbentry.context = info.context;
    cbtable.Insert(cbtable.Used(), cbentry, 1);
}

void CSysInputCallbackRegistry::RemoveCallback(void (*callback)(const SInputCallbackInfo &), SInputCallbackInfo &info)
{
    CTable<SInputCallbackEntry> &cbtable = *devicecallbacks[info.devicetype];
    for (unsigned __int64 i = 0; i < cbtable.Used(); ++i) {
        if (cbtable[i].cb == callback && cbtable[i].port == info.port && cbtable[i].context == info.context)
            cbtable.Remove(i, 1);
    }
}

}
