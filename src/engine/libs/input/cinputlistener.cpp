#include <new>
#pragma warning(disable: 4458)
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
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/input/data/cinputdata.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/io/serializers.h"
#include "game/resource/cradsourceresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include "essentials/callocatorselect.h"
#include "containers/cfixedtable.h"
#include "containers/cflags.h"
#include "input/cinputbinding.h"
#include "input/cinputdevice.h"
#include "numerics/cmath.h"
#include "containers/cmemparms.h"
#include "essentials/cmemory.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/crange.h"
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "essentials/callocator.h"
#include "essentials/centity.h"
#include "containers/ctablext.h"
#include "input/cinputlistener.h"

namespace NRadEngine {

inline unsigned int CInputBinding::operator==(const CInputBinding &o) const { return input == o.input && deviceidx == o.deviceidx; }
inline float MaxMag(float a, float b) { return CMath::Abs(a) > CMath::Abs(b) ? a : b; }
inline CInputAction::CInputAction()
    : actid(0xffffffffffffffffull), elapsed(0), prevelapsed(0), nextrep(0xffffffffffffffffull), holdtime(0), current(0.0f),
      flags(0), valuerange(0.0f, 0.0f)
{
}

}
namespace NRadEngine {
unsigned int CInputListener::RefreshAction(unsigned __int64 idx, unsigned __int64 elapsed, unsigned __int64 &repeataction)
{
    CInputAction &action = actions[idx];
    float value = 0.0f;
    unsigned int valid = 1;
    unsigned int inputpressed = 0;
    const unsigned __int64 numbindings = action.bindings.Used();
    for (unsigned __int64 i = 0; i < numbindings; i++) {
        const CInputBinding &binding = action.bindings[i];
        const CInputDevice *device = devices[binding.deviceidx].device;
        if (device && (device->InputMask() & InputMask())) {
            value = CMath::MaxMag<float>(value, device->InputState(binding.input));
            valid = valid && device->InputValid(binding.input);
        }
    }
    action.current = value;
    action.flags.SetTo(2, valid, 0);
    const unsigned int wason = action.flags.True(8, 0);
    action.prevelapsed = action.elapsed;
    action.flags.Clear(0xc, 0);
    if (value < 0.4f && value > -0.4f) {
        action.elapsed = 0;
        if (action.nextrep != 0xffffffffffffffffull)
            action.nextrep = action.holdtime + (unsigned __int64)repeatdelay;
    } else if (action.flags.False(0x20, 0) || action.valuerange.InClosedRange(action.current)) {
        action.elapsed += elapsed;
        if (action.elapsed >= action.holdtime) {
            action.flags.Set(8, 0);
            inputpressed = 1;
        }
        if ((repeatdelay != 0.0f || repeatmin != 0.0f) && action.elapsed > action.nextrep) {
            repeataction = idx;
            action.flags.Set(4, 0);
            curdelay *= repeatdecay;
            action.nextrep += (unsigned __int64)CMath::Max(curdelay, repeatmin);
        }
    }
    if (!wason && action.flags.True(8, 0))
        action.flags.Set(4, 0);
    action.flags.SetTo(0x10, wason && action.flags.False(8, 0), 0);
    return inputpressed;
}
}
namespace NRadEngine {
CInputListener::CInputListener(CInputDevice *device_)
    : devices(CMemParmsT<unsigned __int64>(8, 0)), repeataction(0xffffffffffffffffull), repeatdelay(0.0f), repeatmin(0.0f),
      repeatdecay(0.0f), actions(CMemParmsT<unsigned __int64>(256, 0)), inputmask(1)
{
    if (device_)
        SetDevice(device_, 0);
}
}
namespace NRadEngine {
CInputListener::~CInputListener()
{
    actions.RemoveAll();
}
}
namespace NRadEngine {

const CInputAction *CInputListener::Action(unsigned __int64 action) const
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index))
        return &actions[index];
    return 0;
}

}
namespace NRadEngine {
void CInputListener::Bind(unsigned __int64 action, CInputDevice &device, unsigned __int64 input) {
    unsigned __int64 deviceidx = ~0ull;
    for (unsigned __int64 i = 0; i < devices.Used(); ++i) {
        if (devices[i].device == &device) {
            deviceidx = i;
            break;
        }
    }
    if (deviceidx == ~0ull)
        deviceidx = AddDevice(&device);
    Bind(action, input, deviceidx);
}
}
namespace NRadEngine {
void CInputListener::Bind(unsigned __int64 action, unsigned __int64 input, unsigned __int64 deviceidx)
{
    CInputBinding binding(input, deviceidx);
    unsigned __int64 index;
    if (actions.BinarySearch(action, index)) {
        unsigned __int64 numbindings = actions[index].bindings.Used();
        for (unsigned __int64 i = 0; i < numbindings; i++)
            if (actions[index].bindings[i] == binding)
                return;
    } else {
        actions.Insert(index, (const CInputAction *)0, 1);
        actions[index].actid = action;
    }
    actions[index].bindings.Grow(binding);
    unsigned __int64 repeataction;
    RefreshAction(index, 0, repeataction);
    actions[index].flags.Clear(4, 0);
}
}
namespace NRadEngine {

void CInputListener::Bind(unsigned __int64 action, const CInputBindingData &binding) {
    const unsigned __int64 deviceidx = DeviceIndex(CInputDeviceID(binding.devicetype, binding.devicename));
    if (deviceidx != (unsigned __int64)-1) {
        const CInputDevice *device = devices[deviceidx].device;
        Bind(action, device->InputID(binding.input), deviceidx);
    }
}
}
namespace NRadEngine {

void CInputListener::ClearBinding(unsigned __int64 action)
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index))
        actions.Remove(index, 1);
}

}
namespace NRadEngine {
void CInputListener::ClearBinding(unsigned __int64 action, unsigned __int64 input, unsigned __int64 deviceidx)
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index)) {
        CInputBinding binding(input, deviceidx);
        CInputAction &a = actions[index];
        const unsigned __int64 numbindings = a.bindings.Used();
        for (unsigned __int64 i = 0; i < numbindings; i++) {
            if (a.bindings[i] == binding) {
                a.bindings.Remove(i);
                break;
            }
        }
        if (a.bindings.Used() == 0)
            actions.Remove(index, 1);
    }
}
}
namespace NRadEngine {
void CInputListener::SetDevice(CInputDevice *device_, unsigned __int64 devidx)
{
    if (devidx >= devices.Used()) {
        SNamedInputDevice entry;
        entry.device = 0;
        entry.name = kEmptySymbol;
        devices.Grow(&entry, devidx + 1 - devices.Used());
    }
    devices[devidx].device = device_;
    devices[devidx].name = device_ ? device_->ID().name : kEmptySymbol;
}
}
namespace NRadEngine {
unsigned __int64 CInputListener::AddDevice(CInputDevice *device_)
{
    unsigned __int64 result;
    for (result = 0; result < devices.Used(); result++) {
        if (!devices[result].device) {
            SetDevice(device_, result);
            return result;
        }
    }
    devices.Grow((const SNamedInputDevice *)0);
    SetDevice(device_, result);
    return result;
}
}
namespace NRadEngine {

void CInputListener::ClearDevice(unsigned __int64 devidx)
{
    if (devidx < devices.Used()) {
        devices[devidx].device = 0;
        devices[devidx].name = kEmptySymbol;
    }
}

void CInputListener::SetHoldTime(unsigned __int64 alias, unsigned __int64 holdtime)
{
    actions[actions.BinarySearch<CInputAction, unsigned __int64>(alias)].holdtime = holdtime;
}

void CInputListener::SetValueRange(unsigned __int64 alias, const CRange &range)
{
    actions[actions.BinarySearch<CInputAction, unsigned __int64>(alias)].valuerange = range;
}

void CInputListener::SetUseRange(unsigned __int64 alias, unsigned int f)
{
    actions[actions.BinarySearch<CInputAction, unsigned __int64>(alias)].flags.SetTo(0x20, f, 0);
}

}
namespace NRadEngine {
void CInputListener::Refresh(unsigned __int64 elapsed)
{
    unsigned int inputpressed = 0;
    for (unsigned __int64 i = 0; i < actions.Used(); i++) {
        if (repeataction != 0xffffffffffffffffull && repeataction != i)
            continue;
        inputpressed = RefreshAction(i, elapsed, repeataction) || inputpressed;
    }
    if (!inputpressed) {
        curdelay = repeatdelay;
        repeataction = 0xffffffffffffffffull;
    }
}
}
namespace NRadEngine {
unsigned int CInputListener::HasDevice(unsigned __int64 action) const
{
    unsigned __int64 index;
    if (!actions.BinarySearch(action, index))
        return 0;
    const CInputAction &actiondata = actions[index];
    unsigned __int64 numbindings = actiondata.bindings.Used();
    for (unsigned __int64 j = 0; j < numbindings; j++) {
        const CInputDevice *device = devices[actiondata.bindings[j].deviceidx].device;
        if (device && device->Valid())
            return 1;
    }
    return 0;
}
}
namespace NRadEngine {

float CInputListener::Analog(unsigned __int64 action) const
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index)) {
        const CInputAction &a = actions[index];
        if (a.holdtime > 0)
            return a.flags.True(8, 0) ? a.current : 0.0f;
        if (a.flags.True(0x20, 0))
            return a.valuerange.InClosedRange(a.current) ? a.current : 0.0f;
        return a.current;
    }
    return 0.0f;
}

__int64 CInputListener::Digital(unsigned __int64 action) const
{
    float v = Analog(action);
    return v > 0.4f ? 1 : (v < -0.4f ? -1 : 0);
}

unsigned int CInputListener::Pressed(unsigned __int64 action) const
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index))
        return actions[index].flags.True_(2);
    return 0;
}

unsigned int CInputListener::Released(unsigned __int64 action) const
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index))
        return actions[index].flags.True_(4);
    return 0;
}

unsigned int CInputListener::Held(unsigned __int64 action, unsigned __int64 elapsed) const
{
    unsigned __int64 index;
    if (actions.BinarySearch(action, index))
        return actions[index].elapsed >= actions[index].holdtime + elapsed;
    return 0;
}

}

namespace NRadEngine {

void CInputListener::BindInputs(const CInputActionList &list, unsigned __int64 firstaction) {
    const unsigned __int64 nactions = list.Count();
    for (unsigned __int64 i = 0; i < nactions; ++i) {
        const CInputActionData &action = list[i];
        const unsigned __int64 nbindings = action.Count();
        if (nbindings > 0) {
            for (unsigned __int64 j = 0; j < nbindings; ++j)
                Bind(firstaction + i, action[j]);
            SetHoldTime(firstaction + i, action.holdtime);
            SetValueRange(firstaction + i, action.valuerange);
            SetUseRange(firstaction + i, action.UseRange());
        }
    }
}
}
