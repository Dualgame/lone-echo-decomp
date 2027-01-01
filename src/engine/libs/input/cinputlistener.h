#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/input/cinputbinding.h"
#include <stddef.h>
namespace NRadEngine { class CInputAction; }
namespace NRadEngine { class CInputDevice; }
namespace NRadEngine { class CInputDeviceID; }
namespace NRadEngine { class CInputBindingData; }
namespace NRadEngine { class CInputActionList; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CRange; }
namespace NRadEngine {
class CInputAction {
public:
    unsigned __int64 actid;
    ::NRadEngine::CFixedTable<::NRadEngine::CInputBinding,32> bindings;
    unsigned __int64 elapsed;
    unsigned __int64 prevelapsed;
    unsigned __int64 nextrep;
    unsigned __int64 holdtime;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float current;
    ::NRadEngine::CRange valuerange;
    CInputAction();
    CInputAction(unsigned __int64);
    static __int64 Compare(const ::NRadEngine::CInputAction &, const unsigned __int64 &);
};
}
static_assert(sizeof(::NRadEngine::CInputAction) == 576, "sizeof NRadEngine::CInputAction");
static_assert(offsetof(::NRadEngine::CInputAction, actid) == 0, "offsetof NRadEngine::CInputAction::actid");
static_assert(offsetof(::NRadEngine::CInputAction, bindings) == 8, "offsetof NRadEngine::CInputAction::bindings");
static_assert(offsetof(::NRadEngine::CInputAction, elapsed) == 528, "offsetof NRadEngine::CInputAction::elapsed");
static_assert(offsetof(::NRadEngine::CInputAction, prevelapsed) == 536, "offsetof NRadEngine::CInputAction::prevelapsed");
static_assert(offsetof(::NRadEngine::CInputAction, nextrep) == 544, "offsetof NRadEngine::CInputAction::nextrep");
static_assert(offsetof(::NRadEngine::CInputAction, holdtime) == 552, "offsetof NRadEngine::CInputAction::holdtime");
static_assert(offsetof(::NRadEngine::CInputAction, flags) == 560, "offsetof NRadEngine::CInputAction::flags");
static_assert(offsetof(::NRadEngine::CInputAction, current) == 564, "offsetof NRadEngine::CInputAction::current");
static_assert(offsetof(::NRadEngine::CInputAction, valuerange) == 568, "offsetof NRadEngine::CInputAction::valuerange");
namespace NRadEngine {
class CInputListener {
public:
    struct SNamedInputDevice {
    public:
        ::NRadEngine::CInputDevice *device = nullptr;
        ::NRadEngine::CSymbol64 name;
    };
    ::NRadEngine::CTableXT<::NRadEngine::CInputListener::SNamedInputDevice> devices;
    unsigned __int64 repeataction;
    float repeatdelay;
    float repeatmin;
    float repeatdecay;
    float curdelay;
    ::NRadEngine::CTableXT<::NRadEngine::CInputAction> actions;
    unsigned __int64 inputmask;
protected:
    unsigned int RefreshAction(unsigned __int64, unsigned __int64, unsigned __int64 &);
public:
    CInputListener(::NRadEngine::CInputDevice *);
    ~CInputListener();
    static __int64 Compare(const ::NRadEngine::CInputAction &, const ::NRadEngine::CInputAction &);
    unsigned __int64 NumDevices() const;
    unsigned __int64 DeviceIndex(const ::NRadEngine::CInputDeviceID &) const;
    unsigned __int64 DeviceIndex(const ::NRadEngine::CInputDevice &) const;
    ::NRadEngine::CInputDevice * Device(unsigned __int64) const;
    ::NRadEngine::CInputDevice * Device(const ::NRadEngine::CInputDeviceID &) const;
    float RepeatDelay() const;
    float RepeatMin() const;
    float RepeatDecay() const;
    unsigned __int64 NumActions() const;
    const ::NRadEngine::CInputAction * Action(unsigned __int64) const;
    unsigned __int64 InputMask() const;
    void SetRepeatDelay(float);
    void SetRepeatMin(float);
    void SetRepeatDecay(float);
    void SetInputMask(unsigned __int64);
    void Bind(unsigned __int64, ::NRadEngine::CInputDevice &, unsigned __int64);
    void Bind(unsigned __int64, unsigned __int64, unsigned __int64);
    void Bind(unsigned __int64, const ::NRadEngine::CInputBindingData &);
    void BindInputs(const ::NRadEngine::CInputActionList &, unsigned __int64);
    void ClearBinding(unsigned __int64);
    void ClearBinding(unsigned __int64, ::NRadEngine::CInputDevice &, unsigned __int64);
    void ClearBinding(unsigned __int64, unsigned __int64, unsigned __int64);
    void ClearBinding(unsigned __int64, const ::NRadEngine::CInputBindingData &);
    void ClearBindings(const ::NRadEngine::CInputActionList &, unsigned __int64);
    void RemoveAllBindings();
    void SetDevice(::NRadEngine::CInputDevice *, unsigned __int64);
    unsigned __int64 AddDevice(::NRadEngine::CInputDevice *);
    void RemoveDevice(::NRadEngine::CInputDevice *, unsigned int);
    void RemoveDeviceBindings(::NRadEngine::CInputDevice *);
    void SetDeviceName(::NRadEngine::CSymbol64, unsigned __int64);
    void ClearDevices();
    void ClearDevice(unsigned __int64);
    void EnableInputRepeat(unsigned __int64, unsigned int);
    unsigned int RepeatEnabled(unsigned __int64) const;
    void SetHoldTime(unsigned __int64, unsigned __int64);
    unsigned __int64 HoldTime(unsigned __int64) const;
    void SetValueRange(unsigned __int64, const ::NRadEngine::CRange &);
    const ::NRadEngine::CRange & ValueRange(unsigned __int64) const;
    void SetUseRange(unsigned __int64, unsigned int);
    unsigned int UseRange(unsigned __int64) const;
    float & RepeatDelay_();
    float & RepeatMin_();
    float & RepeatDecay_();
    void Refresh(unsigned __int64);
    void Refresh(unsigned __int64, unsigned __int64);
    unsigned int Valid(unsigned __int64) const;
    float Analog(unsigned __int64) const;
    __int64 Digital(unsigned __int64) const;
    unsigned int Pressed(unsigned __int64) const;
    unsigned int Released(unsigned __int64) const;
    unsigned int Released(unsigned __int64, unsigned __int64) const;
    unsigned int Held(unsigned __int64, unsigned __int64) const;
    unsigned int HeldReset(unsigned __int64, unsigned __int64);
    unsigned int Repeated(unsigned __int64) const;
    unsigned int HasDevice(unsigned __int64) const;
    void BeginInput(unsigned __int64);
    void EndInput(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CInputListener) == 144, "sizeof NRadEngine::CInputListener");
static_assert(offsetof(::NRadEngine::CInputListener, devices) == 0, "offsetof NRadEngine::CInputListener::devices");
static_assert(offsetof(::NRadEngine::CInputListener, repeataction) == 56, "offsetof NRadEngine::CInputListener::repeataction");
static_assert(offsetof(::NRadEngine::CInputListener, repeatdelay) == 64, "offsetof NRadEngine::CInputListener::repeatdelay");
static_assert(offsetof(::NRadEngine::CInputListener, repeatmin) == 68, "offsetof NRadEngine::CInputListener::repeatmin");
static_assert(offsetof(::NRadEngine::CInputListener, repeatdecay) == 72, "offsetof NRadEngine::CInputListener::repeatdecay");
static_assert(offsetof(::NRadEngine::CInputListener, curdelay) == 76, "offsetof NRadEngine::CInputListener::curdelay");
static_assert(offsetof(::NRadEngine::CInputListener, actions) == 80, "offsetof NRadEngine::CInputListener::actions");
static_assert(offsetof(::NRadEngine::CInputListener, inputmask) == 136, "offsetof NRadEngine::CInputListener::inputmask");
static_assert(sizeof(::NRadEngine::CInputListener::SNamedInputDevice) == 16, "sizeof NRadEngine::CInputListener::SNamedInputDevice");
static_assert(offsetof(::NRadEngine::CInputListener::SNamedInputDevice, device) == 0, "offsetof NRadEngine::CInputListener::SNamedInputDevice::device");
static_assert(offsetof(::NRadEngine::CInputListener::SNamedInputDevice, name) == 8, "offsetof NRadEngine::CInputListener::SNamedInputDevice::name");
namespace NRadEngine {

inline __int64 CInputAction::Compare(const CInputAction &a, const unsigned __int64 &key) {
    return a.actid < key ? -1 : (a.actid > key ? 1 : 0);
}

}

inline void NRadEngine::CInputListener::ClearDevices() { devices.RemoveAll(); }
inline unsigned __int64 NRadEngine::CInputListener::InputMask() const { return inputmask; }
inline unsigned __int64 NRadEngine::CInputListener::NumDevices() const { return devices.Used(); }
#include "engine/libs/input/cinputdevice.h"
inline unsigned __int64 NRadEngine::CInputListener::DeviceIndex(const CInputDeviceID &id) const {
    for (unsigned __int64 i = 0; i < devices.Used(); ++i) {
        if (CInputDeviceID(devices[i].device->ID().type, devices[i].name) == id)
            return i;
    }
    return (unsigned __int64)-1;
}
inline void NRadEngine::CInputListener::RemoveAllBindings() { actions.RemoveAll(); }
