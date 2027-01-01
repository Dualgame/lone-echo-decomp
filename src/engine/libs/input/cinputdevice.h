#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/centity.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/os/input/csysgamepad.h"
#include "engine/libs/os/input/csyskeyboard.h"
#include "engine/libs/os/input/csysmotion.h"
#include "engine/libs/os/input/csysmotioncontroller.h"
#include "engine/libs/os/input/csysmouse.h"
#include "engine/libs/os/input/csystouchpad.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInputDeviceID; }
namespace NRadEngine { enum EGamepadType : int; }
namespace NRadEngine { struct SGamepadState; }
namespace NRadEngine { struct SInputCallbackInfo; }
namespace NRadEngine { struct SKeyboardState; }
namespace NRadEngine { struct SMouseState; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct STouchPadState; }
namespace NRadEngine { struct SMotionState; }
namespace NRadEngine { class CInputDevice; }
namespace NRadEngine { enum EInputStyle : int; }
namespace NRadEngine { class CGamepadInputDevice; }
namespace NRadEngine { class CKeyboardInputDevice; }
namespace NRadEngine { class CMouseInputDevice; }
namespace NRadEngine { class CTouchPadInputDevice; }
namespace NRadEngine { class CMotionInputDevice; }
namespace NRadEngine { class CMotionControllerInputDevice; }
namespace NRadEngine { class CInputRemap; }
namespace NRadEngine {
enum EInputStyle : int { eInputStyleXBox = 0, eInputStylePlayStation = 1, eInputStylePC = 2 };
}
namespace NRadEngine {
class CInputRemap {
public:
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> names;
    ::NRadEngine::CSimpleMap<::NRadEngine::CSymbol64,unsigned __int64> indices;
    void Initialize(const ::NRadEngine::CSymbol64 *, unsigned __int64);
    void Shutdown();
    ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    unsigned __int64 InputCount() const;
};
}
static_assert(sizeof(::NRadEngine::CInputRemap) == 96, "sizeof NRadEngine::CInputRemap");
static_assert(offsetof(::NRadEngine::CInputRemap, names) == 0, "offsetof NRadEngine::CInputRemap::names");
static_assert(offsetof(::NRadEngine::CInputRemap, indices) == 56, "offsetof NRadEngine::CInputRemap::indices");
namespace NRadEngine {
class CInputDeviceID {
public:
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CSymbol64 name;
    static __int64 Compare(const ::NRadEngine::CInputDeviceID &, const ::NRadEngine::CInputDeviceID &);
    CInputDeviceID(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned int operator==(const ::NRadEngine::CInputDeviceID &) const;
};
}
static_assert(sizeof(::NRadEngine::CInputDeviceID) == 16, "sizeof NRadEngine::CInputDeviceID");
static_assert(offsetof(::NRadEngine::CInputDeviceID, type) == 0, "offsetof NRadEngine::CInputDeviceID::type");
static_assert(offsetof(::NRadEngine::CInputDeviceID, name) == 8, "offsetof NRadEngine::CInputDeviceID::name");
namespace NRadEngine {
class CInputDevice : public ::NRadEngine::CEntity {
public:
    ::NRadEngine::CInputDeviceID id;
    unsigned __int64 index;
    unsigned __int64 inputmask;
    CInputDevice(const ::NRadEngine::CInputDeviceID &, unsigned __int64);
    virtual ~CInputDevice();
    const ::NRadEngine::CInputDeviceID & ID() const;
    unsigned __int64 Index() const;
    ::NRadEngine::CSymbol64 Type() const;
    virtual unsigned int Valid() const;
    unsigned __int64 InputMask() const;
    void SetInputMask(unsigned __int64);
    virtual void SetIndex(unsigned __int64);
    virtual void Update();
    virtual void ToolsModeUpdate(int *);
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const = 0;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const = 0;
    virtual unsigned __int64 InputCount() const = 0;
    virtual float InputState(unsigned __int64) const;
    virtual unsigned int InputValid(unsigned __int64) const;
    virtual void BeginInput(unsigned __int64);
    virtual void EndInput(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CInputDevice) == 40, "sizeof NRadEngine::CInputDevice");
static_assert(offsetof(::NRadEngine::CInputDevice, id) == 8, "offsetof NRadEngine::CInputDevice::id");
static_assert(offsetof(::NRadEngine::CInputDevice, index) == 24, "offsetof NRadEngine::CInputDevice::index");
static_assert(offsetof(::NRadEngine::CInputDevice, inputmask) == 32, "offsetof NRadEngine::CInputDevice::inputmask");
namespace NRadEngine {
class CGamepadInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::SGamepadState state;
    ::NRadEngine::SPad<4> pad_;
    CGamepadInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    virtual void SetIndex(unsigned __int64);
    ::NRadEngine::EGamepadType Type() const;
    const ::NRadEngine::SGamepadState & State() const;
    virtual void Update();
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    void EnableMotor(float, float, float, float) const;
    void DisableMotor() const;
    unsigned int IsRemote() const;
    unsigned int IsConnected() const;
    static void GamepadInputSignalChangedCb(const ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CGamepadInputDevice) == 208, "sizeof NRadEngine::CGamepadInputDevice");
static_assert(offsetof(::NRadEngine::CGamepadInputDevice, state) == 40, "offsetof NRadEngine::CGamepadInputDevice::state");
static_assert(offsetof(::NRadEngine::CGamepadInputDevice, pad_) == 204, "offsetof NRadEngine::CGamepadInputDevice::pad_");
namespace NRadEngine {
class CKeyboardInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::SKeyboardState state;
    CKeyboardInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    const ::NRadEngine::SKeyboardState & State() const;
    virtual void Update();
    virtual void ToolsModeUpdate(int *);
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    void SetCooperativeLevel(int *, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CKeyboardInputDevice) == 64, "sizeof NRadEngine::CKeyboardInputDevice");
static_assert(offsetof(::NRadEngine::CKeyboardInputDevice, state) == 40, "offsetof NRadEngine::CKeyboardInputDevice::state");
namespace NRadEngine {
class CMouseInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::SMouseState state;
    CMouseInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    virtual void SetIndex(unsigned __int64);
    const ::NRadEngine::SMouseState & State() const;
    virtual void Update();
    virtual void ToolsModeUpdate(int *);
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    ::NRadEngine::C2Vector AbsolutePos() const;
    static void MouseInputSignalChangedCb(const ::NRadEngine::SInputCallbackInfo &);
    void SetCooperativeLevel(int *, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CMouseInputDevice) == 96, "sizeof NRadEngine::CMouseInputDevice");
static_assert(offsetof(::NRadEngine::CMouseInputDevice, state) == 40, "offsetof NRadEngine::CMouseInputDevice::state");
namespace NRadEngine {
class CTouchPadInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::STouchPadState state;
    CTouchPadInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    virtual void SetIndex(unsigned __int64);
    const ::NRadEngine::STouchPadState & State() const;
    virtual void Update();
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    virtual unsigned int InputValid(unsigned __int64) const;
    static void TouchPadInputSignalChangedCb(const ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CTouchPadInputDevice) == 272, "sizeof NRadEngine::CTouchPadInputDevice");
static_assert(offsetof(::NRadEngine::CTouchPadInputDevice, state) == 40, "offsetof NRadEngine::CTouchPadInputDevice::state");
namespace NRadEngine {
class CMotionInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::SMotionState state;
    CMotionInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    virtual void SetIndex(unsigned __int64);
    const ::NRadEngine::SMotionState & State() const;
    virtual void Update();
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    static void MotionInputSignalChangedCb(const ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CMotionInputDevice) == 88, "sizeof NRadEngine::CMotionInputDevice");
static_assert(offsetof(::NRadEngine::CMotionInputDevice, state) == 40, "offsetof NRadEngine::CMotionInputDevice::state");
namespace NRadEngine {
class CMotionControllerInputDevice : public ::NRadEngine::CInputDevice {
public:
    ::NRadEngine::SMotionControllerState state;
    CMotionControllerInputDevice(unsigned __int64 = (unsigned __int64)-1);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    virtual unsigned int Valid() const;
    virtual void SetIndex(unsigned __int64);
    virtual void Update();
    virtual unsigned __int64 InputID(::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::CSymbol64 InputName(unsigned __int64) const;
    virtual unsigned __int64 InputCount() const;
    virtual float InputState(unsigned __int64) const;
    void EnableMotor(const ::NRadEngine::CTable<float> &, const ::NRadEngine::CTable<float> &) const;
    void DisableMotor() const;
    static void MCInputSignalChangedCb(const ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CMotionControllerInputDevice) == 160, "sizeof NRadEngine::CMotionControllerInputDevice");
static_assert(offsetof(::NRadEngine::CMotionControllerInputDevice, state) == 40, "offsetof NRadEngine::CMotionControllerInputDevice::state");
namespace NRadEngine {
class CInputDeviceSet {
public:
    struct SInputMaskState {
    public:
        unsigned __int64 gamepadmasks[8];
        unsigned __int64 keyboardmasks[8];
        unsigned __int64 micemasks[8];
        unsigned __int64 touchpadmasks[2];
        unsigned __int64 motionmasks[1];
        unsigned __int64 motioncontrollermasks[8];
    };
    ::NRadEngine::CGamepadInputDevice gamepads[8];
    ::NRadEngine::CKeyboardInputDevice keyboards[8];
    ::NRadEngine::CMouseInputDevice mice[8];
    ::NRadEngine::CTouchPadInputDevice touchpads[2];
    ::NRadEngine::CMotionInputDevice motions[1];
    ::NRadEngine::CMotionControllerInputDevice motioncontrollers[8];
    ::NRadEngine::CTable<::NRadEngine::CInputDevice *> active;
    ::NRadEngine::CStack<::NRadEngine::CInputDeviceSet::SInputMaskState,::NRadEngine::CTable> inputmaskstack;
protected:
    void AssignDevices(::NRadEngine::CFlagsT<unsigned int,1>, void *, unsigned __int64, unsigned __int64);
public:
    void Initialize();
    void Shutdown();
    void Update();
    void ToolsModeUpdate(int *);
    void Enumerate();
    unsigned __int64 NumValidGamepads();
    unsigned __int64 NumValidMCs();
    ::NRadEngine::EInputStyle PrimaryInputStyle();
    void PushInputMask(unsigned __int64);
    void PopInputMask();
    ::NRadEngine::CGamepadInputDevice & Gamepad(unsigned __int64);
    ::NRadEngine::CKeyboardInputDevice & Keyboard(unsigned __int64);
    ::NRadEngine::CMouseInputDevice & Mouse(unsigned __int64);
    ::NRadEngine::CTouchPadInputDevice & TouchPad(unsigned __int64);
    ::NRadEngine::CMotionInputDevice & Motion(unsigned __int64);
    ::NRadEngine::CMotionControllerInputDevice & MotionController(unsigned __int64);
    ::NRadEngine::CInputDevice * Device(unsigned __int64, unsigned __int64);
    static const ::NRadEngine::CInputRemap * InputRemap(::NRadEngine::CSymbol64);
    static unsigned __int64 DeviceIdx(::NRadEngine::CSymbol64);
    static const char * DeviceTypeName(::NRadEngine::CSymbol64);
protected:
    template <class T0, __int64 N1> void AssignDevices(T0 devices[N1])
    {
        AssignDevices(T0::PortsValid(), devices, N1, sizeof(T0));
    }
};
}
static_assert(sizeof(::NRadEngine::CInputDeviceSet) == 4968, "sizeof NRadEngine::CInputDeviceSet");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, gamepads) == 0, "offsetof NRadEngine::CInputDeviceSet::gamepads");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, keyboards) == 1664, "offsetof NRadEngine::CInputDeviceSet::keyboards");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, mice) == 2176, "offsetof NRadEngine::CInputDeviceSet::mice");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, touchpads) == 2944, "offsetof NRadEngine::CInputDeviceSet::touchpads");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, motions) == 3488, "offsetof NRadEngine::CInputDeviceSet::motions");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, motioncontrollers) == 3576, "offsetof NRadEngine::CInputDeviceSet::motioncontrollers");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, active) == 4856, "offsetof NRadEngine::CInputDeviceSet::active");
static_assert(offsetof(::NRadEngine::CInputDeviceSet, inputmaskstack) == 4912, "offsetof NRadEngine::CInputDeviceSet::inputmaskstack");
static_assert(sizeof(::NRadEngine::CInputDeviceSet::SInputMaskState) == 280, "sizeof NRadEngine::CInputDeviceSet::SInputMaskState");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, gamepadmasks) == 0, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::gamepadmasks");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, keyboardmasks) == 64, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::keyboardmasks");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, micemasks) == 128, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::micemasks");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, touchpadmasks) == 192, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::touchpadmasks");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, motionmasks) == 208, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::motionmasks");
static_assert(offsetof(::NRadEngine::CInputDeviceSet::SInputMaskState, motioncontrollermasks) == 216, "offsetof NRadEngine::CInputDeviceSet::SInputMaskState::motioncontrollermasks");
namespace NRadEngine {
inline CMotionControllerInputDevice & CInputDeviceSet::MotionController(unsigned __int64 idx) { RAD_ASSERT(i < eMaxMotionControllers); return motioncontrollers[idx]; }
inline CKeyboardInputDevice & CInputDeviceSet::Keyboard(unsigned __int64 idx) { RAD_ASSERT(i < eMaxKeyboards); return keyboards[idx]; }
inline CMouseInputDevice & CInputDeviceSet::Mouse(unsigned __int64 idx) { RAD_ASSERT(i < eMaxMice); return mice[idx]; }

inline CGamepadInputDevice & CInputDeviceSet::Gamepad(unsigned __int64 idx) { RAD_ASSERT(i < eMaxGamepads); return gamepads[idx]; }
inline CTouchPadInputDevice & CInputDeviceSet::TouchPad(unsigned __int64 idx) { return touchpads[idx]; }
inline CMotionInputDevice & CInputDeviceSet::Motion(unsigned __int64 idx) { return motions[idx]; }
}

namespace NRadEngine {
inline CInputDeviceID::CInputDeviceID(CSymbol64 t, CSymbol64 n) : type(t), name(n) {}
inline unsigned int CInputDeviceID::operator==(const CInputDeviceID &rhs) const { return type == rhs.type && name == rhs.name; }

inline CInputDevice::CInputDevice(const CInputDeviceID & id_, unsigned __int64 index_)
    : CEntity(), id(id_), index(index_), inputmask(1) {}

inline CGamepadInputDevice::CGamepadInputDevice(unsigned __int64 idx)
    : CInputDevice(CInputDeviceID(RAD_SYM("Gamepad"), kEmptySymbol), idx)
    , state()
    , pad_(0)
{
    for (unsigned __int64 i = 0; i < eGamepadInputCount; ++i)
        state.inputs[i] = 0.0f;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CKeyboardInputDevice::Valid() const
{
    return index != static_cast<unsigned __int64>(-1) && CSysKeyboard::PortValid(index);
}
}

namespace NRadEngine {
inline unsigned int CMouseInputDevice::Valid() const
{
    return index != static_cast<unsigned __int64>(-1) && CSysMouse::PortValid(index);
}
}

namespace NRadEngine {
inline CTouchPadInputDevice::CTouchPadInputDevice(unsigned __int64 idx) : CInputDevice(CInputDeviceID(RAD_SYM("TouchPad"), kEmptySymbol), idx), state() {
    for (unsigned __int64 i = 0; i < 54; ++i)
        state.inputs[i] = 0.0f;
}
}

namespace NRadEngine {
inline CKeyboardInputDevice::CKeyboardInputDevice(unsigned __int64 idx) : CInputDevice(CInputDeviceID(RAD_SYM("Keyboard"), kEmptySymbol), idx), state() {
}
inline CMouseInputDevice::CMouseInputDevice(unsigned __int64 idx) : CInputDevice(CInputDeviceID(RAD_SYM("Mouse"), kEmptySymbol), idx), state() {
    for (unsigned __int64 i = 0; i < 11; ++i)
        state.inputs[i] = 0.0f;
}
inline CMotionInputDevice::CMotionInputDevice(unsigned __int64 idx) : CInputDevice(CInputDeviceID(RAD_SYM("Motion"), kEmptySymbol), idx), state() {
    for (unsigned __int64 i = 0; i < 10; ++i)
        state.inputs[i] = 0.0f;
}
inline CMotionControllerInputDevice::CMotionControllerInputDevice(unsigned __int64 idx) : CInputDevice(CInputDeviceID(RAD_SYM("MC"), kEmptySymbol), idx), state() {
    for (unsigned __int64 i = 0; i < 28; ++i)
        state.inputs[i] = 0.0f;
}
}

namespace NRadEngine {
inline void CInputDevice::ToolsModeUpdate(int *) { Update(); }
}

namespace NRadEngine {
inline unsigned int CGamepadInputDevice::Valid() const {
    return index != static_cast<unsigned __int64>(-1) && CSysGamepad::PortValid(index);
}
}

namespace NRadEngine {
inline unsigned int CMotionControllerInputDevice::Valid() const {
    return index != static_cast<unsigned __int64>(-1) && CSysMotionController::PortValid(index);
}
}

namespace NRadEngine {
inline unsigned int CInputDevice::Valid() const { return 0; }
inline void CInputDevice::Update() {}
}

#include "engine/libs/os/input/csysmotion.h"
namespace NRadEngine {
inline unsigned int CMotionInputDevice::Valid() const { return index != static_cast<unsigned __int64>(-1) && CSysMotion::PortValid(index); }
}

namespace NRadEngine {
inline CInputDevice::~CInputDevice() {}
}

inline const ::NRadEngine::CInputDeviceID & NRadEngine::CInputDevice::ID() const { return id; }
inline unsigned __int64 NRadEngine::CInputDevice::Index() const { return index; }
inline unsigned __int64 NRadEngine::CInputDevice::InputMask() const { return inputmask; }
inline void NRadEngine::CInputDevice::SetInputMask(unsigned __int64 a0) { inputmask = a0; }
inline const ::NRadEngine::SKeyboardState & NRadEngine::CKeyboardInputDevice::State() const { return state; }
