#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { enum EGamepadType : int; }
namespace NRadEngine { enum EGamepadInputResult : int; }
namespace NRadEngine { class CiRange; }
namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine {
enum EGamepadInputResult : int { eGamepadInputOk = 0, eGamepadInputDeviceInvalid = 1, eGamepadInputNotInitialized = 2, eGamepadInputQueryFailed = 3, eGamepadInputInvalidParameter = 4, eGamepadInputPrivRequired = 5, eGamepadInputFatal = 6 };
}
namespace NRadEngine {
enum EGamepadType : int { eGamepadXBox = 0, eGamepadPlayStation = 1, eGamepadUnknown = 2, eGamepadInvalid = 3 };
}
namespace NRadEngine {
enum EGamepadInput : int { eGamepadLeftAnalogX = 0, eGamepadLeftAnalogY = 1, eGamepadLeftAnalogAngle = 2, eGamepadLeftAnalogMagnitude = 3, eGamepadLAnalogRight = 4, eGamepadLAnalogLeft = 5, eGamepadLAnalogUp = 6, eGamepadLAnalogDown = 7, eGamepadRightAnalogX = 8, eGamepadRightAnalogY = 9, eGamepadRightAnalogAngle = 10, eGamepadRightAnalogMagnitude = 11, eGamepadRAnalogRight = 12, eGamepadRAnalogLeft = 13, eGamepadRAnalogUp = 14, eGamepadRAnalogDown = 15, eGamepadLeftShoulder1 = 16, eGamepadLeftShoulder2 = 17, eGamepadRightShoulder1 = 18, eGamepadRightShoulder2 = 19, eGamepadDPadUp = 20, eGamepadDPadDown = 21, eGamepadDPadLeft = 22, eGamepadDPadRight = 23, eGamepadFaceButton1 = 24, eGamepadFaceButton2 = 25, eGamepadFaceButton3 = 26, eGamepadFaceButton4 = 27, eGamepadControlButton1 = 28, eGamepadControlButton2 = 29, eGamepadLeftStickButton = 30, eGamepadRightStickButton = 31, eGamepadTouchPad = 32, eGamepadTouchPadClick = 33, eGamepadTouchPadX0 = 34, eGamepadTouchPadY0 = 35, eGamepadInputCount = 36, eGamepadInvalidInput = 65535 };
}
namespace NRadEngine {
struct SGamepadState {
public:
    int handle;
    float inputs[36];
    unsigned int wasconnected;
    unsigned int isconnected;
    unsigned int isremote;
    ::NRadEngine::SPad<4> padding;
    SGamepadState();
};
}
static_assert(sizeof(::NRadEngine::SGamepadState) == 164, "sizeof NRadEngine::SGamepadState");
static_assert(offsetof(::NRadEngine::SGamepadState, handle) == 0, "offsetof NRadEngine::SGamepadState::handle");
static_assert(offsetof(::NRadEngine::SGamepadState, inputs) == 4, "offsetof NRadEngine::SGamepadState::inputs");
static_assert(offsetof(::NRadEngine::SGamepadState, wasconnected) == 148, "offsetof NRadEngine::SGamepadState::wasconnected");
static_assert(offsetof(::NRadEngine::SGamepadState, isconnected) == 152, "offsetof NRadEngine::SGamepadState::isconnected");
static_assert(offsetof(::NRadEngine::SGamepadState, isremote) == 156, "offsetof NRadEngine::SGamepadState::isremote");
static_assert(offsetof(::NRadEngine::SGamepadState, padding) == 160, "offsetof NRadEngine::SGamepadState::padding");
namespace NRadEngine {
class CSysGamepad {
public:
    static void Initialize();
    static void Shutdown();
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static ::NRadEngine::EGamepadType Type(unsigned __int64);
    static unsigned __int64 CountGamepads();
    static ::NRadEngine::EGamepadInputResult Update(unsigned __int64);
    static void EnableMotor(unsigned __int64, float, float, float, float);
    static void DisableMotor(unsigned __int64);
    static unsigned int IsRemote(unsigned __int64);
    static unsigned int IsConnected(unsigned __int64);
    static void NormalizeAnalogInput(const int, const int, const ::NRadEngine::CiRange &, float &, float &, float &, float &);
    static void ApplyBandDeadzone(float &, float &, const float);
    static void ApplyCircularDeadzone(float &, float &, const float);
    static void SetControllerConnectionCB(void (*)(unsigned __int64, unsigned int, void *), void *);
    static ::NRadEngine::LocalUserID UserForGamepad(unsigned __int64);
    static unsigned __int64 GamepadForUser(::NRadEngine::LocalUserID);
    static void ShowSignInUI(unsigned __int64, unsigned int);
    static unsigned int SignInPending();
    static unsigned int PopSignInResult(unsigned __int64 &, ::NRadEngine::LocalUserID &, ::NRadEngine::LocalUserID &, unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CSysGamepad) == 1, "sizeof NRadEngine::CSysGamepad");

namespace NRadEngine {
inline SGamepadState::SGamepadState()
    : handle(-1), wasconnected(0), isconnected(0), isremote(0), padding(0) {}
}

inline unsigned __int64 NRadEngine::CSysGamepad::NumPorts() { return 12; }
inline unsigned int NRadEngine::CSysGamepad::PopSignInResult(unsigned __int64 &, ::NRadEngine::LocalUserID &, ::NRadEngine::LocalUserID &, unsigned int &) { return 0; }
inline void NRadEngine::CSysGamepad::ShowSignInUI(unsigned __int64, unsigned int) {}
inline unsigned int NRadEngine::CSysGamepad::SignInPending() { return 0; }
