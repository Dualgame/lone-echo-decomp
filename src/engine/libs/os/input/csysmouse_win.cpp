#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "os/input/csysmouse.h"
#include "os/input/csysinputcallbackregistry.h"
#include "essentials/cglobal.h"
#include "os/csyswindow.h"
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <guiddef.h>
#include <stddef.h>
struct IDirectInputDevice8A;
struct HWND__;
namespace NRadEngine {
struct SMouseData {
public:
    ::IDirectInputDevice8A * device;
    ::_GUID guid;
    ::HWND__ * window;
    unsigned __int64 exclusive : 1;
    unsigned __int64 padding : 63;
    SMouseData();
};
}
static_assert(sizeof(::NRadEngine::SMouseData) == 40, "sizeof NRadEngine::SMouseData");
static_assert(offsetof(::NRadEngine::SMouseData, device) == 0, "offsetof NRadEngine::SMouseData::device");
static_assert(offsetof(::NRadEngine::SMouseData, guid) == 8, "offsetof NRadEngine::SMouseData::guid");
static_assert(offsetof(::NRadEngine::SMouseData, window) == 24, "offsetof NRadEngine::SMouseData::window");

namespace NRadEngine {

inline SMouseData::SMouseData() : device(NULL), guid(), window(NULL), exclusive(0) {}
static const unsigned __int64 kMaxMice = 7;

static IDirectInput8A *kDirectInput = NULL;
static SMouseData kDIMice[7];
static SMouseState kMouseState[7];

static BOOL CALLBACK EnumMiceCB(const DIDEVICEINSTANCEA *deviceinst, void *context)
{
    unsigned __int64 unused = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < kMaxMice; ++i) {
        if (deviceinst->guidInstance == kDIMice[i].guid)
            return DIENUM_CONTINUE;
        if (!kDIMice[i].device && unused == (unsigned __int64)-1)
            unused = i;
    }
    if (unused == (unsigned __int64)-1)
        return DIENUM_STOP;
    if (deviceinst->guidInstance != GUID_SysMouse)
        return DIENUM_CONTINUE;
    SMouseData &mouse = kDIMice[unused];
    if (FAILED(kDirectInput->CreateDevice(deviceinst->guidInstance, &mouse.device, NULL))) {
        mouse.device = NULL;
        return DIENUM_CONTINUE;
    }
    mouse.device->SetDataFormat(&c_dfDIMouse2);
    CSysMouse::SetCooperativeLevel(unused, NULL, 0);
    return unused < kMaxMice;
}

void CSysMouse::Initialize()
{
    DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void **)&kDirectInput, NULL);
    for (unsigned __int64 i = 0; i < kMaxMice; ++i)
        for (unsigned __int64 j = 0; j < 11; ++j)
            kMouseState[i].inputs[j] = 0.0f;
    if (kDirectInput)
        kDirectInput->EnumDevices(DI8DEVCLASS_POINTER, EnumMiceCB, NULL, DIEDFL_ATTACHEDONLY);
}

void CSysMouse::Shutdown()
{
    if (kDirectInput) {
        kDirectInput->Release();
        kDirectInput = NULL;
    }
}

unsigned int CSysMouse::PortValid(unsigned __int64 index)
{
    return index < kMaxMice && kDIMice[index].device != NULL;
}

CFlagsT<unsigned int, 1> CSysMouse::PortsValid()
{
    CFlagsT<unsigned int, 1> c;
    for (unsigned __int64 i = 0; i < kMaxMice; ++i) {
        if (kDIMice[i].device != NULL)
            c.Set_(i);
    }
    return c;
}

EMouseInputResult CSysMouse::Update(unsigned __int64 portindex, int *handle)
{
    IDirectInputDevice8A *const &device = kDIMice[portindex].device;
    if (!device)
        return eMouseInputDeviceInvalid;
    DIMOUSESTATE2 mousestate = {};
    float inputs[11] = { 0.0f };
    EMouseInputResult res = eMouseInputOk;
    if (res == eMouseInputOk && !kDIMice[portindex].window) {
        if (handle) {
            if (!CSysWindow::ExternalProcessWindowHasFocus(handle))
                res = eMouseInputQueryFailed;
        } else if (!CSysWindow::ProcessWindowHasFocus()) {
            res = eMouseInputQueryFailed;
        }
    }
    if (res == eMouseInputOk && FAILED(device->Poll())) {
        device->Acquire();
        res = eMouseInputQueryFailed;
    }
    if (res == eMouseInputOk && FAILED(device->GetDeviceState(sizeof(DIMOUSESTATE2), &mousestate)))
        res = eMouseInputQueryFailed;
    if (res == eMouseInputOk) {
        inputs[eMouseXAxis] = (float)mousestate.lX;
        inputs[eMouseYAxis] = (float)mousestate.lY;
        inputs[eMouseWheel] = (float)mousestate.lZ / WHEEL_DELTA;
        for (unsigned __int64 i = eMouseLeftButton; i < 11; ++i)
            inputs[i] = (mousestate.rgbButtons[i - eMouseLeftButton] & 0x80) ? 1.0f : 0.0f;
    }
    CURSORINFO cursorinfo;
    cursorinfo.cbSize = sizeof(CURSORINFO);
    if (GetCursorInfo(&cursorinfo)) {
        inputs[eMouseXAbsolute] = (float)cursorinfo.ptScreenPos.x;
        inputs[eMouseYAbsolute] = (float)cursorinfo.ptScreenPos.y;
    }
    CGlobal<CSysInputCallbackRegistry, 0> registry(NULL);
    for (unsigned __int64 i = 0; i < 11; ++i) {
        if (CMath::FuzzyCmpNE(inputs[i], kMouseState[portindex].inputs[i], 4.76837158e-07f)) {
            SInputCallbackInfo cbinfo(eMouse, portindex, i, inputs[i], NULL);
            registry->SendCallback(cbinfo);
            kMouseState[portindex].inputs[i] = inputs[i];
        }
    }
    return res;
}

void CSysMouse::SetCooperativeLevel(unsigned __int64 index, int *window, unsigned int exclusive)
{
    SMouseData &mouse = kDIMice[index];
    if (mouse.device && (mouse.window != (HWND)window || mouse.exclusive != exclusive)) {
        mouse.exclusive = exclusive;
        mouse.window = (HWND)window;
        DWORD coop = (mouse.window ? DISCL_FOREGROUND : DISCL_BACKGROUND) | (exclusive ? DISCL_EXCLUSIVE : DISCL_NONEXCLUSIVE);
        mouse.device->Unacquire();
        mouse.device->SetCooperativeLevel(mouse.window, coop);
        mouse.device->Acquire();
    }
}

}
