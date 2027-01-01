#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "essentials/padding.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"
#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "os/thread/csysthread.h"
#include "threading/cspinlock.h"
#include "threading/cspinlocker.h"
#include "threading/cthread.h"
#include "numerics/cirange.h"
#include "os/input/csysgamepad.h"
#include "os/input/csysinputcallbackregistry.h"
#include "essentials/cglobal.h"
#include "os/input/csysgamepad_win.h"
#include "engine/cengine.h"

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <windows.h>
#include <dinput.h>
#include "gs/compute/cgcomputelighting.h"
#include "gs/cgresourcetracker.h"
#include "gs/compute/cgautoexposurecs.h"
#include "gs/cgshadowmappool.h"
#include "engine/libs/threading/cthread.h"
#include <stddef.h>
struct IDirectInput8A;
namespace NRadEngine {
class CEnumerateThread : public ::NRadEngine::CThread {
public:
    ::IDirectInput8A * diobject;
    CEnumerateThread(::IDirectInput8A *);
    virtual void Main();
};
}
static_assert(sizeof(::NRadEngine::CEnumerateThread) == 48, "sizeof NRadEngine::CEnumerateThread");
static_assert(offsetof(::NRadEngine::CEnumerateThread, diobject) == 40, "offsetof NRadEngine::CEnumerateThread::diobject");
namespace NRadEngine {

static IDirectInput8A *gDiobject = NULL;
CSysGamePadWin::SDInputFFData CSysGamePadWin::dinputffeffects[4];
static SGamepadState kGamepadState[12];
static const float kDeadZone = CMath::Abs(0.2f);
static CiRange kRawAnalogRange(-1000, 1000);
static const float kCircularDeadZone = CMath::Sqrt(kDeadZone * kDeadZone * 2.0f);
static __declspec(align(64)) CSpinLock enumeratelock;
static STempJoystickTable enumeratetable;

static CEnumerateThread &GetEnumerateThread(IDirectInput8A *diobject) {
    static CEnumerateThread gEnumerateThread(diobject);
    return gEnumerateThread;
}

CEnumerateThread::CEnumerateThread(IDirectInput8A *object) : diobject(object) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing enumerate thread: %p", diobject); } while (0);
}

void CEnumerateThread::Main() {
    while (Running()) {
        if (!diobject) {
            Sleep(5000);
            continue;
        }
        STempJoystickTable temptable;
        diobject->EnumDevices(DI8DEVCLASS_GAMECTRL, CSysGamePadWin::EnumJoysticksCB, &temptable, DIEDFL_ATTACHEDONLY);
        {
            CSpinLocker locker(enumeratelock, 0, 1);
            enumeratetable = temptable;
        }
        Sleep(1000);
    }
}

int CSysGamePadWin::EnumObjectsCB(const DIDEVICEOBJECTINSTANCEA *objectinst, void *context) {
    IDirectInputDevice8A *device = (IDirectInputDevice8A *)context;
    if (objectinst->dwType & DIDFT_AXIS) {
        DIPROPRANGE range;
        range.diph.dwSize = sizeof(DIPROPRANGE);
        range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        range.diph.dwHow = DIPH_BYID;
        range.diph.dwObj = objectinst->dwType;
        range.lMin = kRawAnalogRange.Low();
        range.lMax = kRawAnalogRange.High();
        DIPROPDWORD deadzone;
        deadzone.diph.dwSize = sizeof(DIPROPDWORD);
        deadzone.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        deadzone.diph.dwHow = DIPH_BYID;
        deadzone.diph.dwObj = objectinst->dwType;
        deadzone.dwData = 0;
        if (FAILED(device->SetProperty(DIPROP_DEADZONE, &deadzone.diph)))
            return DIENUM_STOP;
        if (FAILED(device->SetProperty(DIPROP_RANGE, &range.diph)))
            return DIENUM_STOP;
    }
    return DIENUM_CONTINUE;
}

int CSysGamePadWin::EnumJoysticksCB(const DIDEVICEINSTANCEA *deviceinst, void *context) {
    if (deviceinst->guidProduct.Data1 == eGuidX360)
        return DIENUM_CONTINUE;
    if (deviceinst->guidProduct.Data1 != eGuidTwinUSBAdapter && deviceinst->guidProduct.Data1 != eGuidPS3SixAxis)
        return DIENUM_CONTINUE;
    for (unsigned __int64 i = 0; i < kMaxPorts; ++i) {
        if (!IsDInputPort(i))
            continue;
        if (devices[i].guid == deviceinst->guidInstance) {
            devices[i].flags.Set(1);
            return DIENUM_CONTINUE;
        }
    }
    do { } while (0);
    STempJoystickTable *temptable = (STempJoystickTable *)context;
    if (!temptable || temptable->curridx == 4)
        return DIENUM_STOP;
    IDirectInputDevice8A *device = NULL;
    if (FAILED(gDiobject->CreateDevice(deviceinst->guidInstance, &device, NULL)))
        return DIENUM_CONTINUE;
    if (FAILED(device->SetDataFormat(&c_dfDIJoystick2)))
        return DIENUM_CONTINUE;
    if (FAILED(device->EnumObjects(EnumObjectsCB, device, DIDFT_ALL)))
        return DIENUM_CONTINUE;
    temptable->devices[temptable->curridx].guid = deviceinst->guidInstance;
    temptable->devices[temptable->curridx].device = device;
    return ++temptable->curridx < 4;
}

void CSysGamePadWin::InitDInput() {
    do { } while (0);
    DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void **)&gDiobject, NULL);
    for (unsigned __int64 i = 0; i < 4; ++i)
        for (unsigned __int64 j = 0; j < 36; ++j)
            kGamepadState[i].inputs[j] = 0.0f;
    CEnumerateThread &thread = GetEnumerateThread(gDiobject);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Forking enumerate thread: %p : %p", &thread, gDiobject); } while (0);
    thread.Fork(0);
    thread.SetLowPriority();
}

void CSysGamePadWin::ShutdownDInput() {
    CEnumerateThread &thread = GetEnumerateThread(gDiobject);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Joining enumerate thread: %p", &thread); } while (0);
    thread.Join(1);
    if (gDiobject) {
        gDiobject->Release();
        gDiobject = NULL;
    }
}

}
namespace NRadEngine {
unsigned __int64 CSysGamePadWin::UpdateDeviceTable(const SJoystickDevice *temptable, unsigned __int64 tempcount) {
    unsigned __int64 devicecount = 0;
    unsigned __int64 availablecount = 0;
    unsigned __int64 availableslots[4];
    for (unsigned __int64 i = 0; i < kMaxPorts; ++i) {
        if (!IsDInputPort(i))
            continue;
        if (devices[i].flags.False(1)) {
            devices[i].Reset();
            availableslots[availablecount++] = i;
        } else {
            devices[i].flags.Clear(1);
            ++devicecount;
        }
    }
    for (unsigned __int64 k = 0; k < tempcount; ++k, --availablecount) {
        if (!availablecount)
            break;
        devices[availableslots[k]] = temptable[k];
        devices[availableslots[k]].flags.Clear(1);
        ++devicecount;
    }
    return devicecount;
}
}
namespace NRadEngine {

unsigned int CSysGamePadWin::PortValidDInput(unsigned __int64 index) {
    return devices[index].device != NULL;
}

}
namespace NRadEngine {
unsigned __int64 CSysGamePadWin::CountDInputGamepads() {
    if (!gDiobject)
        return 0;
    STempJoystickTable temptable;
    {
        CSpinLocker locker(enumeratelock, 0, 1);
        temptable = enumeratetable;
    }
    return UpdateDeviceTable(temptable.devices, temptable.curridx);
}
}

void NRadEngine::CSysGamePadWin::DisableDInputMotor(unsigned __int64 port)
{
    if (!IsDInputPort(port))
        return;
    if (!dinputffeffects[port - 8].AcquiredExclusively())
        return;
    IDirectInputEffect *effect = dinputffeffects[port - 8].effect;
    if (!effect)
        return;
    effect->Stop();
}
