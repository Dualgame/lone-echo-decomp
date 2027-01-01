#include "engine/libs/essentials/inspect.h"
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include "containers/cflags.h"
#include "os/input/csyskeyboard.h"
#include "os/csyswindow.h"

namespace NRadEngine {

struct SKeyboardData {
    IDirectInputDevice8A *device;
    GUID guid;
    HWND window;
    unsigned __int64 exclusive : 1;
    unsigned __int64 padding : 63;
    SKeyboardData() : device(NULL), guid(), window(NULL), exclusive(0) {}
};
static_assert(sizeof(SKeyboardData) == 40, "sizeof SKeyboardData");

static const unsigned __int64 kMaxKeyboards = 7;
static IDirectInput8A *kDirectInput = NULL;
static SKeyboardData kDIKeyboards[kMaxKeyboards];

static unsigned short kDIToKeyCodes[240] = {
    104, 44, 35, 36, 37, 38, 39, 40, 41, 42, 43, 34, 61, 62, 63, 64, 24, 30, 12, 25, 27, 32, 28, 16, 22, 23, 65, 66, 71, 2, 8, 26,
    11, 13, 14, 15, 17, 18, 19, 69, 70, 60, 0, 67, 33, 31, 10, 29, 9, 21, 20, 72, 73, 74, 1, 89, 4, 75, 68, 45, 46, 47, 48, 49,
    50, 51, 52, 53, 54, 87, 58, 101, 102, 103, 90, 98, 99, 100, 91, 95, 96, 97, 94, 93, 104, 104, 104, 56, 55, 104, 104, 104, 104, 104,
    104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104,
    104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104,
    104, 104, 104, 104, 104, 104, 92, 3, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104,
    104, 104, 104, 88, 104, 104, 5, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 59, 104, 79, 83, 104, 104, 85, 104, 86,
    104, 80, 84, 104, 77, 78, 104, 104, 104, 104, 104, 104, 104, 6, 7, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104, 104,
    104, 104, 104, 104, 104, 104,
};

}
namespace NRadEngine {
void CSysKeyboard::Initialize()
{
    DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void **)&kDirectInput, NULL);
    if (kDirectInput) {
        HRESULT hr = kDirectInput->CreateDevice(GUID_SysKeyboard, &kDIKeyboards[0].device, NULL);
        if (FAILED(hr) || !kDIKeyboards[0].device) {
            kDIKeyboards[0].device = NULL;
            return;
        }
        kDIKeyboards[0].device->SetDataFormat(&c_dfDIKeyboard);
        SetCooperativeLevel(0, NULL, 0);
    }
}
}
namespace NRadEngine {

void CSysKeyboard::Shutdown()
{
    if (kDirectInput) {
        kDirectInput->Release();
        kDirectInput = NULL;
    }
}

unsigned int CSysKeyboard::PortValid(unsigned __int64 index)
{
    return index < kMaxKeyboards && kDIKeyboards[index].device != NULL;
}

CFlagsT<unsigned int, 1> CSysKeyboard::PortsValid()
{
    CFlagsT<unsigned int, 1> c;
    for (unsigned __int64 i = 0; i < kMaxKeyboards; ++i) {
        if (kDIKeyboards[i].device != NULL)
            c.Set_(i);
    }
    return c;
}

static inline bool KeyBit(unsigned int v, unsigned int bit) { return ((v >> bit) & 1) != 0; }

EKeyboardInputResult CSysKeyboard::GetState(unsigned __int64 portindex, SKeyboardState &state, int *handle)
{
    if (portindex >= kMaxKeyboards)
        return eKeyboardInputInvalidParameter;
    if (!kDIKeyboards[portindex].device)
        return eKeyboardInputInvalidParameter;
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    EKeyboardInputResult res = eKeyboardInputOk;
    if (!kDIKeyboards[portindex].window) {
        if (handle) {
            if (!CSysWindow::ExternalProcessWindowHasFocus(handle))
                res = eKeyboardInputQueryFailed;
        } else if (!CSysWindow::ProcessWindowHasFocus()) {
            res = eKeyboardInputQueryFailed;
        }
    }
    if (res == eKeyboardInputOk) {
        if (FAILED(kDIKeyboards[portindex].device->GetDeviceState(sizeof(buffer), buffer))) {
            kDIKeyboards[portindex].device->Acquire();
            res = eKeyboardInputQueryFailed;
        }
    }
    for (unsigned __int64 i = 0; i < 240; ++i)
        state.keys.SetTo_(kDIToKeyCodes[i], KeyBit(buffer[i], 7));
    return res;
}

void CSysKeyboard::SetCooperativeLevel(unsigned __int64 index, int *window, unsigned int exclusive)
{
    SKeyboardData &kb = kDIKeyboards[index];
    if (kb.device && (kb.window != (HWND)window || kb.exclusive != exclusive)) {
        kb.exclusive = exclusive;
        kb.window = (HWND)window;
        HWND rootwnd = GetAncestor((HWND)window, GA_ROOT);
        kb.device->Unacquire();
        DWORD coop = (rootwnd ? DISCL_FOREGROUND : DISCL_BACKGROUND) | (exclusive ? DISCL_EXCLUSIVE : DISCL_NONEXCLUSIVE);
        kb.device->SetCooperativeLevel(rootwnd, coop);
        kb.device->Acquire();
    }
}

}
