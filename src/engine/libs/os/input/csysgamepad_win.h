#pragma once

#include "engine/libs/containers/cflags.h"
#include <guiddef.h>
#include <stddef.h>
namespace NRadEngine { struct SJoystickDevice; }
struct DIDEVICEOBJECTINSTANCEA;
struct DIDEVICEINSTANCEA;
namespace NRadEngine { class CSysGamePadWin; }
struct DIJOYSTATE2;
namespace NRadEngine { struct SGamepadState; }
struct _XINPUT_GAMEPAD;
namespace NRadEngine { enum EGamepadInputResult : int; }
struct IDirectInputEffect;
namespace NRadEngine {
enum EGamepadProductGuid : int { eGuidTwinUSBAdapter = 67600, eGuidPS3SixAxis = 40371532, eGuidX360 = 42861662 };
}
namespace NRadEngine {
struct SJoystickDevice {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int pad;
    ::_GUID guid;
    float motorheavy;
    float motorlight;
    unsigned __int64 rumblets;
    void *device;
    void Reset();
};
}
static_assert(sizeof(::NRadEngine::SJoystickDevice) == 48, "sizeof NRadEngine::SJoystickDevice");
static_assert(offsetof(::NRadEngine::SJoystickDevice, flags) == 0, "offsetof NRadEngine::SJoystickDevice::flags");
static_assert(offsetof(::NRadEngine::SJoystickDevice, pad) == 4, "offsetof NRadEngine::SJoystickDevice::pad");
static_assert(offsetof(::NRadEngine::SJoystickDevice, guid) == 8, "offsetof NRadEngine::SJoystickDevice::guid");
static_assert(offsetof(::NRadEngine::SJoystickDevice, motorheavy) == 24, "offsetof NRadEngine::SJoystickDevice::motorheavy");
static_assert(offsetof(::NRadEngine::SJoystickDevice, motorlight) == 28, "offsetof NRadEngine::SJoystickDevice::motorlight");
static_assert(offsetof(::NRadEngine::SJoystickDevice, rumblets) == 32, "offsetof NRadEngine::SJoystickDevice::rumblets");
static_assert(offsetof(::NRadEngine::SJoystickDevice, device) == 40, "offsetof NRadEngine::SJoystickDevice::device");
namespace NRadEngine {
class CSysGamePadWin {
public:
    struct SDInputFFData {
    public:
        ::IDirectInputEffect * effect;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::CFlagsT<unsigned int,1> pad;
        SDInputFFData();
        unsigned int AcquiredExclusively();
    };
    static const unsigned __int64 kMaxPorts;
    static const unsigned __int64 kFirstXInputPort;
    static const unsigned __int64 kMaxXInputPorts;
    static const unsigned __int64 kFirstPFWInputPort;
    static const unsigned __int64 kMaxPFWInputPorts;
    static const unsigned __int64 kFirstDInputPort;
    static const unsigned __int64 kMaxDInputPorts;
    static int EnumObjectsCB(const ::DIDEVICEOBJECTINSTANCEA *, void *);
    static int EnumJoysticksCB(const ::DIDEVICEINSTANCEA *, void *);
protected:
    CSysGamePadWin();
    CSysGamePadWin(const ::NRadEngine::CSysGamePadWin &);
    static ::NRadEngine::CSysGamePadWin::SDInputFFData dinputffeffects[4];
    static unsigned __int64 UpdateDeviceTable(const ::NRadEngine::SJoystickDevice *, unsigned __int64);
    static void DInputFireEvents(::DIJOYSTATE2 &, unsigned __int64);
    static void DInputToGamepadState(::DIJOYSTATE2 &, ::NRadEngine::SGamepadState &);
    static void AttemptToAcquireDevice(unsigned __int64);
    static void XInputFireEvents(::_XINPUT_GAMEPAD &, unsigned __int64);
    static void XInputToGamepadState(::_XINPUT_GAMEPAD &, ::NRadEngine::SGamepadState &);
    static unsigned int IsPFWInputConnected(int);
public:
    static ::NRadEngine::SJoystickDevice devices[12];
    static unsigned int IsPortValid(unsigned __int64);
    static unsigned int IsDInputPort(unsigned __int64);
    static unsigned int IsXInputPort(unsigned __int64);
    static unsigned int IsPFWInputPort(unsigned __int64);
    static void InitXInput();
    static void ShutdownXInput();
    static unsigned int PortValidXInput(unsigned __int64);
    static unsigned __int64 CountXInputGamepads();
    static ::NRadEngine::EGamepadInputResult GetXInputState(unsigned __int64, ::NRadEngine::SGamepadState &);
    static ::NRadEngine::EGamepadInputResult UpdateXInputState(unsigned __int64);
    static void EnableXInputMotor(unsigned __int64, float, float);
    static void DisableXInputMotor(unsigned __int64);
    static unsigned int IsXInputRemote(unsigned __int64);
    static unsigned int IsXInputConnected(unsigned __int64);
    static void SetXInputControllerConnectionCB(void (*)(unsigned __int64, unsigned int, void *), void *);
    static void InitDInput();
    static void ShutdownDInput();
    static unsigned int PortValidDInput(unsigned __int64);
    static unsigned __int64 CountDInputGamepads();
    static ::NRadEngine::EGamepadInputResult GetDInputState(unsigned __int64, ::NRadEngine::SGamepadState &);
    static ::NRadEngine::EGamepadInputResult UpdateDInputState(unsigned __int64);
    static void EnableDInputMotor(unsigned __int64, float, float);
    static void DisableDInputMotor(unsigned __int64);
    static unsigned int IsDInputRemote(unsigned __int64);
    static void InitDInputFFEffects();
};
}
static_assert(sizeof(::NRadEngine::CSysGamePadWin) == 1, "sizeof NRadEngine::CSysGamePadWin");
static_assert(sizeof(::NRadEngine::CSysGamePadWin::SDInputFFData) == 16, "sizeof NRadEngine::CSysGamePadWin::SDInputFFData");
static_assert(offsetof(::NRadEngine::CSysGamePadWin::SDInputFFData, effect) == 0, "offsetof NRadEngine::CSysGamePadWin::SDInputFFData::effect");
static_assert(offsetof(::NRadEngine::CSysGamePadWin::SDInputFFData, flags) == 8, "offsetof NRadEngine::CSysGamePadWin::SDInputFFData::flags");
static_assert(offsetof(::NRadEngine::CSysGamePadWin::SDInputFFData, pad) == 12, "offsetof NRadEngine::CSysGamePadWin::SDInputFFData::pad");
namespace NRadEngine {
struct STempJoystickTable {
public:
    unsigned __int64 curridx;
    ::NRadEngine::SJoystickDevice devices[4];
    STempJoystickTable();
};
}
static_assert(sizeof(::NRadEngine::STempJoystickTable) == 200, "sizeof NRadEngine::STempJoystickTable");
static_assert(offsetof(::NRadEngine::STempJoystickTable, curridx) == 0, "offsetof NRadEngine::STempJoystickTable::curridx");
static_assert(offsetof(::NRadEngine::STempJoystickTable, devices) == 8, "offsetof NRadEngine::STempJoystickTable::devices");

inline unsigned int NRadEngine::CSysGamePadWin::IsXInputPort(unsigned __int64 port) { return port >= 0 && port < 4; }
inline unsigned int NRadEngine::CSysGamePadWin::IsDInputPort(unsigned __int64 port) { return port >= 8 && port < 12; }
__declspec(selectany) const unsigned __int64 NRadEngine::CSysGamePadWin::kMaxPorts = 12;
__declspec(selectany) const unsigned __int64 NRadEngine::CSysGamePadWin::kMaxXInputPorts = 4;
inline void NRadEngine::SJoystickDevice::Reset() {
    device = 0;
    motorlight = 0.0f;
    motorheavy = 0.0f;
    rumblets = 0;
    *(unsigned __int64 *)&guid = 0;
    *((unsigned __int64 *)&guid + 1) = 0;
}

inline unsigned int NRadEngine::CSysGamePadWin::IsPortValid(unsigned __int64 port) { return port < kMaxPorts; }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSysGamePadWin::SDInputFFData::SDInputFFData() : effect(nullptr), flags(0), pad(0) {}
inline NRadEngine::STempJoystickTable::STempJoystickTable() : curridx(0) {}

inline unsigned int NRadEngine::CSysGamePadWin::IsDInputRemote(unsigned __int64) { return 0; }
inline unsigned int NRadEngine::CSysGamePadWin::IsXInputRemote(unsigned __int64) { return 0; }
inline unsigned int NRadEngine::CSysGamePadWin::SDInputFFData::AcquiredExclusively() { return flags.True(1); }
