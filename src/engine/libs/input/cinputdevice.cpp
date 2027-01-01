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
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "containers/cflags.h"
#include "input/cinputdevice.h"
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "containers/csimplekeytable.h"
#include "containers/csimpletable.h"
#include "essentials/csymbol64.h"
#include "os/input/csysgamepad.h"
#include "os/input/csysinputcallbackregistry.h"
#include "os/input/csyskeyboard.h"
#include "os/input/csysmotioncontroller.h"
#include "os/input/csysmouse.h"
#include "os/input/csystouchpad.h"
#include "containers/ctable.h"
#include "essentials/utils.h"
#include "essentials/callocator.h"
#include "engine/libs/os/input/csysmotion.h"
namespace NRadEngine {
typedef CSimpleKey<unsigned __int64, CSymbol64> SInputRemapKey;
template <> inline void CSimpleKeyTable<unsigned __int64, CSimpleTable, CSymbol64>::AddKey(CSymbol64 key, const unsigned __int64 &value)
{
    ++n;
    SInputRemapKey &newkey = GetLast();
    newkey.value = value;
    newkey.identifier = key;
    char *valueaddr = (char *)&newkey.value;
    const __int64 endpadsz = (char *)&newkey + sizeof(newkey) - (valueaddr + sizeof(unsigned __int64));
    if (endpadsz > 0)
        CMemory::Fill(valueaddr + sizeof(unsigned __int64), 0, endpadsz);
    SetUnsorted();
}
}

namespace NRadEngine {

static const CSymbol64 kGamepadInputNames[36] = {
    RAD_SYM("LeftAnalogX"),
    RAD_SYM("LeftAnalogY"),
    RAD_SYM("LeftAnalogAngle"),
    RAD_SYM("LeftAnalogMagnitude"),
    RAD_SYM("LAnalogRight"),
    RAD_SYM("LAnalogLeft"),
    RAD_SYM("LAnalogUp"),
    RAD_SYM("LAnalogDown"),
    RAD_SYM("RightAnalogX"),
    RAD_SYM("RightAnalogY"),
    RAD_SYM("RightAnalogAngle"),
    RAD_SYM("RightAnalogMagnitude"),
    RAD_SYM("RAnalogRight"),
    RAD_SYM("RAnalogLeft"),
    RAD_SYM("RAnalogUp"),
    RAD_SYM("RAnalogDown"),
    RAD_SYM("LeftShoulder1"),
    RAD_SYM("LeftShoulder2"),
    RAD_SYM("RightShoulder1"),
    RAD_SYM("RightShoulder2"),
    RAD_SYM("DPadUp"),
    RAD_SYM("DPadDown"),
    RAD_SYM("DPadLeft"),
    RAD_SYM("DPadRight"),
    RAD_SYM("FaceButton1"),
    RAD_SYM("FaceButton2"),
    RAD_SYM("FaceButton3"),
    RAD_SYM("FaceButton4"),
    RAD_SYM("ControlButton1"),
    RAD_SYM("ControlButton2"),
    RAD_SYM("LeftStickButton"),
    RAD_SYM("RightStickButton"),
    RAD_SYM("TouchPad"),
    RAD_SYM("TouchPadClick"),
    RAD_SYM("TouchPadX0"),
    RAD_SYM("TouchPadY0"),
};

static const CSymbol64 kMCInputNames[28] = {
    RAD_SYM("FaceButton1"),
    RAD_SYM("FaceButton2"),
    RAD_SYM("FaceButton3"),
    RAD_SYM("FaceButton4"),
    RAD_SYM("LeftStickButton"),
    RAD_SYM("RightStickButton"),
    RAD_SYM("LeftAnalogX"),
    RAD_SYM("LeftAnalogY"),
    RAD_SYM("RightAnalogX"),
    RAD_SYM("RightAnalogY"),
    RAD_SYM("LeftIndexTrigger"),
    RAD_SYM("RightIndexTrigger"),
    RAD_SYM("LeftHandTrigger"),
    RAD_SYM("RightHandTrigger"),
    RAD_SYM("GestureFaceButton1"),
    RAD_SYM("GestureFaceButton2"),
    RAD_SYM("GestureFaceButton3"),
    RAD_SYM("GestureFaceButton4"),
    RAD_SYM("GestureLeftStick"),
    RAD_SYM("GestureRightStick"),
    RAD_SYM("GestureThumbUpLeftStick"),
    RAD_SYM("GestureThumbUpRightStick"),
    RAD_SYM("GestureLeftIndexTrigger"),
    RAD_SYM("GestureRightIndexTrigger"),
    RAD_SYM("GestureLeftIndexPoint"),
    RAD_SYM("GestureRightIndexPoint"),
    RAD_SYM("StartButton"),
    RAD_SYM("BackButton"),
};

static const CSymbol64 kMouseInputNames[11] = {
    RAD_SYM("XAxis"),
    RAD_SYM("YAxis"),
    RAD_SYM("Wheel"),
    RAD_SYM("WheelH"),
    RAD_SYM("XAbsolute"),
    RAD_SYM("YAbsolute"),
    RAD_SYM("LeftButton"),
    RAD_SYM("RightButton"),
    RAD_SYM("CenterButton"),
    RAD_SYM("ExtraButton1"),
    RAD_SYM("ExtraButton2"),
};

static const CSymbol64 kTouchPadInputNames[54] = {
    RAD_SYM("ID0"),
    RAD_SYM("X0"),
    RAD_SYM("Y0"),
    RAD_SYM("DeltaX0"),
    RAD_SYM("DeltaY0"),
    RAD_SYM("Pressure0"),
    RAD_SYM("ID1"),
    RAD_SYM("X1"),
    RAD_SYM("Y1"),
    RAD_SYM("DeltaX1"),
    RAD_SYM("DeltaY1"),
    RAD_SYM("Pressure1"),
    RAD_SYM("ID2"),
    RAD_SYM("X2"),
    RAD_SYM("Y2"),
    RAD_SYM("DeltaX2"),
    RAD_SYM("DeltaY2"),
    RAD_SYM("Pressure2"),
    RAD_SYM("ID3"),
    RAD_SYM("X3"),
    RAD_SYM("Y3"),
    RAD_SYM("DeltaX3"),
    RAD_SYM("DeltaY3"),
    RAD_SYM("Pressure3"),
    RAD_SYM("ID4"),
    RAD_SYM("X4"),
    RAD_SYM("Y4"),
    RAD_SYM("DeltaX4"),
    RAD_SYM("DeltaY4"),
    RAD_SYM("Pressure4"),
    RAD_SYM("ID5"),
    RAD_SYM("X5"),
    RAD_SYM("Y5"),
    RAD_SYM("DeltaX5"),
    RAD_SYM("DeltaY5"),
    RAD_SYM("Pressure5"),
    RAD_SYM("ID6"),
    RAD_SYM("X6"),
    RAD_SYM("Y6"),
    RAD_SYM("DeltaX6"),
    RAD_SYM("DeltaY6"),
    RAD_SYM("Pressure6"),
    RAD_SYM("ID7"),
    RAD_SYM("X7"),
    RAD_SYM("Y7"),
    RAD_SYM("DeltaX7"),
    RAD_SYM("DeltaY7"),
    RAD_SYM("Pressure7"),
    RAD_SYM("ID8"),
    RAD_SYM("X8"),
    RAD_SYM("Y8"),
    RAD_SYM("DeltaX8"),
    RAD_SYM("DeltaY8"),
    RAD_SYM("Pressure8"),
};

static const CSymbol64 kMotionInputNames[10] = {
    RAD_SYM("AccelX"),
    RAD_SYM("AccelY"),
    RAD_SYM("AccelZ"),
    RAD_SYM("AngularVelX"),
    RAD_SYM("AngularVelY"),
    RAD_SYM("AngularVelZ"),
    RAD_SYM("OrientationX"),
    RAD_SYM("OrientationY"),
    RAD_SYM("OrientationZ"),
    RAD_SYM("OrientationW"),
};
static const CSymbol64 kKeyboardInputNames[105] = {
    RAD_SYM("LeftShift"),
    RAD_SYM("RightShift"),
    RAD_SYM("LeftControl"),
    RAD_SYM("RightControl"),
    RAD_SYM("LeftAlt"),
    RAD_SYM("RightAlt"),
    RAD_SYM("LeftOS"),
    RAD_SYM("RightOS"),
    RAD_SYM("A"),
    RAD_SYM("B"),
    RAD_SYM("C"),
    RAD_SYM("D"),
    RAD_SYM("E"),
    RAD_SYM("F"),
    RAD_SYM("G"),
    RAD_SYM("H"),
    RAD_SYM("I"),
    RAD_SYM("J"),
    RAD_SYM("K"),
    RAD_SYM("L"),
    RAD_SYM("M"),
    RAD_SYM("N"),
    RAD_SYM("O"),
    RAD_SYM("P"),
    RAD_SYM("Q"),
    RAD_SYM("R"),
    RAD_SYM("S"),
    RAD_SYM("T"),
    RAD_SYM("U"),
    RAD_SYM("V"),
    RAD_SYM("W"),
    RAD_SYM("X"),
    RAD_SYM("Y"),
    RAD_SYM("Z"),
    RAD_SYM("0"),
    RAD_SYM("1"),
    RAD_SYM("2"),
    RAD_SYM("3"),
    RAD_SYM("4"),
    RAD_SYM("5"),
    RAD_SYM("6"),
    RAD_SYM("7"),
    RAD_SYM("8"),
    RAD_SYM("9"),
    RAD_SYM("Escape"),
    RAD_SYM("F1"),
    RAD_SYM("F2"),
    RAD_SYM("F3"),
    RAD_SYM("F4"),
    RAD_SYM("F5"),
    RAD_SYM("F6"),
    RAD_SYM("F7"),
    RAD_SYM("F8"),
    RAD_SYM("F9"),
    RAD_SYM("F10"),
    RAD_SYM("F11"),
    RAD_SYM("F12"),
    RAD_SYM("PrintScreen"),
    RAD_SYM("ScrollLock"),
    RAD_SYM("Pause"),
    RAD_SYM("Tilde"),
    RAD_SYM("Minus"),
    RAD_SYM("Equal"),
    RAD_SYM("Backspace"),
    RAD_SYM("Tab"),
    RAD_SYM("OpenBracket"),
    RAD_SYM("CloseBracket"),
    RAD_SYM("Backslash"),
    RAD_SYM("CapsLock"),
    RAD_SYM("Semicolon"),
    RAD_SYM("Apostrophe"),
    RAD_SYM("Enter"),
    RAD_SYM("Comma"),
    RAD_SYM("Period"),
    RAD_SYM("Slash"),
    RAD_SYM("Space"),
    RAD_SYM("Application"),
    RAD_SYM("Insert"),
    RAD_SYM("Delete"),
    RAD_SYM("Home"),
    RAD_SYM("End"),
    RAD_SYM("PageUp"),
    RAD_SYM("PageDown"),
    RAD_SYM("Up"),
    RAD_SYM("Down"),
    RAD_SYM("Left"),
    RAD_SYM("Right"),
    RAD_SYM("NumpadLock"),
    RAD_SYM("NumpadDivide"),
    RAD_SYM("NumpadMultiply"),
    RAD_SYM("NumpadSubtract"),
    RAD_SYM("NumpadAdd"),
    RAD_SYM("NumpadEnter"),
    RAD_SYM("NumpadPeriod"),
    RAD_SYM("Numpad0"),
    RAD_SYM("Numpad1"),
    RAD_SYM("Numpad2"),
    RAD_SYM("Numpad3"),
    RAD_SYM("Numpad4"),
    RAD_SYM("Numpad5"),
    RAD_SYM("Numpad6"),
    RAD_SYM("Numpad7"),
    RAD_SYM("Numpad8"),
    RAD_SYM("Numpad9"),
    RAD_SYM("Unknown"),
};
static CInputRemap *kGamepadInputRemap = 0;
static CInputRemap *kMCInputRemap = 0;
static CInputRemap *kMouseInputRemap = 0;
static CInputRemap *kTouchPadInputRemap = 0;
static CInputRemap *kMotionInputRemap = 0;
static CInputRemap *kKeyboardInputRemap = 0;

void CInputRemap::Initialize(const CSymbol64 *names_, unsigned __int64 count)
{
    names.SetExternalReadOnly(names_, count);
    indices.Init(count, 0, &CMemoryContext::Current());
    for (unsigned __int64 i = 0; i < count; ++i)
        indices.AddKey(names[i], i);
    indices.Prepare();
}

void CInputRemap::Shutdown()
{
    indices.Reset(0);
    names.Reset();
}

inline CSymbol64 CInputRemap::InputName(unsigned __int64 id) const { return names[id]; }
inline unsigned __int64 CInputRemap::InputCount() const { return names.Used(); }

static inline CSysInputCallbackRegistry *Registry() { return CGlobal<CSysInputCallbackRegistry, 0>::Instance(); }
unsigned __int64 CInputRemap::InputID(CSymbol64 name) const
{
    unsigned __int64 index = indices.FindKey(name);
    if (index != (unsigned __int64)-1)
        return indices.GetValue(index);
    return (unsigned __int64)-1;
}

float CInputDevice::InputState(unsigned __int64) const { return 0.0f; }
unsigned int CInputDevice::InputValid(unsigned __int64) const { return Valid(); }
void CInputDevice::BeginInput(unsigned __int64) {}
void CInputDevice::SetIndex(unsigned __int64 idx) { index = idx; }
void CInputDevice::EndInput(unsigned __int64) {}
}

namespace NRadEngine {
void CGamepadInputDevice::SetIndex(unsigned __int64 idx)
{
    if (idx != (unsigned __int64)-1) {
        SInputCallbackInfo info((EInputDeviceType)0, idx, 0, 0.0f, 0);
        Registry()->AddCallback(GamepadInputSignalChangedCb, info);
    } else {
        SInputCallbackInfo info((EInputDeviceType)1, index, 0, 0.0f, 0);
        Registry()->RemoveCallback(GamepadInputSignalChangedCb, info);
    }
    index = idx;
}
}
namespace NRadEngine {

void CGamepadInputDevice::Update() {}

unsigned __int64 CGamepadInputDevice::InputID(CSymbol64 name) const { return kGamepadInputRemap->InputID(name); }
CSymbol64 CGamepadInputDevice::InputName(unsigned __int64 inputid) const { return kGamepadInputRemap->InputName(inputid); }
unsigned __int64 CGamepadInputDevice::InputCount() const { return kGamepadInputRemap->InputCount(); }

float CGamepadInputDevice::InputState(unsigned __int64 input) const
{
    if (input != (unsigned __int64)-1 && Valid())
        return state.inputs[input];
    return 0.0f;
}

void CGamepadInputDevice::EnableMotor(float, float, float, float) const
{
}

void CGamepadInputDevice::DisableMotor() const
{
}

void CGamepadInputDevice::GamepadInputSignalChangedCb(const SInputCallbackInfo &info)
{
    const unsigned __int64 port = info.port;
    CInputDeviceSet *set = CGlobal<CInputDeviceSet, 0>::Instance();
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (set->gamepads[i].index == port) {
            CGamepadInputDevice *device = &set->gamepads[i];
            if (device)
                device->state.inputs[info.inputsignal] = info.signalval;
            return;
        }
    }
}

void CKeyboardInputDevice::Update()
{
    if (index != (unsigned __int64)-1 && CSysKeyboard::GetState(index, state, 0) == eKeyboardInputDeviceInvalid)
        SetIndex((unsigned __int64)-1);
}
void CKeyboardInputDevice::ToolsModeUpdate(int *extwinhandle)
{
    if (index != (unsigned __int64)-1 && CSysKeyboard::GetState(index, state, extwinhandle) == eKeyboardInputDeviceInvalid)
        SetIndex((unsigned __int64)-1);
}

unsigned __int64 CKeyboardInputDevice::InputID(CSymbol64 name) const { return kKeyboardInputRemap->InputID(name); }
CSymbol64 CKeyboardInputDevice::InputName(unsigned __int64 inputid) const { return kKeyboardInputRemap->InputName(inputid); }
unsigned __int64 CKeyboardInputDevice::InputCount() const { return kKeyboardInputRemap->InputCount(); }
}

namespace NRadEngine {
float CKeyboardInputDevice::InputState(unsigned __int64 input) const
{
    if (input == (unsigned __int64)-1 || !Valid())
        return 0.0f;
    return state.keys.True_(input) ? 1.0f : 0.0f;
}
}
namespace NRadEngine {

void CMouseInputDevice::SetIndex(unsigned __int64 idx)
{
    if (idx != (unsigned __int64)-1) {
        SInputCallbackInfo info((EInputDeviceType)1, idx, 0, 0.0f, 0);
        Registry()->AddCallback(MouseInputSignalChangedCb, info);
    } else {
        SInputCallbackInfo info((EInputDeviceType)1, index, 0, 0.0f, 0);
        Registry()->RemoveCallback(MouseInputSignalChangedCb, info);
    }
    index = idx;
}

void CMouseInputDevice::Update() {}
void CMouseInputDevice::ToolsModeUpdate(int *) {}

unsigned __int64 CMouseInputDevice::InputID(CSymbol64 name) const { return kMouseInputRemap->InputID(name); }
CSymbol64 CMouseInputDevice::InputName(unsigned __int64 inputid) const { return kMouseInputRemap->InputName(inputid); }
unsigned __int64 CMouseInputDevice::InputCount() const { return kMouseInputRemap->InputCount(); }

float CMouseInputDevice::InputState(unsigned __int64 input) const
{
    if (input != (unsigned __int64)-1 && Valid())
        return state.inputs[input];
    return 0.0f;
}

void CMouseInputDevice::MouseInputSignalChangedCb(const SInputCallbackInfo &info)
{
    const unsigned __int64 port = info.port;
    CInputDeviceSet *set = CGlobal<CInputDeviceSet, 0>::Instance();
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (set->mice[i].index == port) {
            CMouseInputDevice *device = &set->mice[i];
            if (device)
                device->state.inputs[info.inputsignal] = info.signalval;
            return;
        }
    }
}

void CMouseInputDevice::SetCooperativeLevel(int *, unsigned int)
{
}

void CTouchPadInputDevice::SetIndex(unsigned __int64 idx)
{
    if (idx != (unsigned __int64)-1) {
        SInputCallbackInfo info((EInputDeviceType)3, idx, 0, 0.0f, 0);
        Registry()->AddCallback(TouchPadInputSignalChangedCb, info);
    } else {
        SInputCallbackInfo info((EInputDeviceType)3, index, 0, 0.0f, 0);
        Registry()->RemoveCallback(TouchPadInputSignalChangedCb, info);
    }
    index = idx;
}

void CTouchPadInputDevice::Update()
{
    if (index != (unsigned __int64)-1 && CSysTouchPad::Update(index) == eTouchPadInputDeviceInvalid)
        SetIndex((unsigned __int64)-1);
}

unsigned __int64 CTouchPadInputDevice::InputID(CSymbol64 name) const { return kTouchPadInputRemap->InputID(name); }
CSymbol64 CTouchPadInputDevice::InputName(unsigned __int64 inputid) const { return kTouchPadInputRemap->InputName(inputid); }
unsigned __int64 CTouchPadInputDevice::InputCount() const { return kTouchPadInputRemap->InputCount(); }

float CTouchPadInputDevice::InputState(unsigned __int64 input) const
{
    if (input < 54 && Valid())
        return state.inputs[input];
    return 0.0f;
}

unsigned int CTouchPadInputDevice::InputValid(unsigned __int64 input) const
{
    if (input < 54 && Valid())
        return state.inputs[(input / 6) * 6 + 5] > 1.1920929e-07f;
    return 0;
}
}

namespace NRadEngine {
void CTouchPadInputDevice::TouchPadInputSignalChangedCb(const SInputCallbackInfo &info)
{
    CTouchPadInputDevice *device = 0;
    for (unsigned __int64 i = 0; i < 2; ++i) {
        if (CGlobal<CInputDeviceSet, 0>::Instance()->TouchPad(i).Index() == info.port) {
            device = &CGlobal<CInputDeviceSet, 0>::Instance()->TouchPad(i);
            break;
        }
    }
    if (device)
        device->state.inputs[info.inputsignal] = info.signalval;
}
}
namespace NRadEngine {
}

namespace NRadEngine {
void CMotionInputDevice::SetIndex(unsigned __int64 idx)
{
    if (idx != (unsigned __int64)-1) {
        SInputCallbackInfo info((EInputDeviceType)4, idx, 0, 0.0f, 0);
        Registry()->AddCallback(MotionInputSignalChangedCb, info);
    } else {
        SInputCallbackInfo info((EInputDeviceType)4, index, 0, 0.0f, 0);
        Registry()->RemoveCallback(MotionInputSignalChangedCb, info);
    }
    index = idx;
}
}
namespace NRadEngine {
}

namespace NRadEngine {
void CMotionInputDevice::Update() {
    if (index != ~0ull && CSysMotion::Update(index) == 1)
        SetIndex(~0ull);
}
}
namespace NRadEngine {
}

namespace NRadEngine {
unsigned __int64 CMotionInputDevice::InputID(CSymbol64 name) const { return kMotionInputRemap->InputID(name); }
}
namespace NRadEngine {
}

namespace NRadEngine {
CSymbol64 CMotionInputDevice::InputName(unsigned __int64 a0) const { return kMotionInputRemap->InputName(a0); }
}
namespace NRadEngine {
}

namespace NRadEngine {
unsigned __int64 CMotionInputDevice::InputCount() const { return kMotionInputRemap->names.Count(); }
}
namespace NRadEngine {
float CMotionInputDevice::InputState(unsigned __int64 input) const
{
    if (input != (unsigned __int64)-1 && Valid())
        return state.inputs[input];
    return 0.0f;
}
void CMotionInputDevice::MotionInputSignalChangedCb(const SInputCallbackInfo &info)
{
    const unsigned __int64 port = info.port;
    CInputDeviceSet *set = CGlobal<CInputDeviceSet, 0>::Instance();
    for (unsigned __int64 i = 0; i < 1; ++i) {
        if (set->motions[i].index == port) {
            CMotionInputDevice *motion = &set->motions[i];
            if (motion)
                motion->state.inputs[info.inputsignal] = info.signalval;
            return;
        }
    }
}

void CMotionControllerInputDevice::SetIndex(unsigned __int64 idx)
{
    SInputCallbackInfo info((EInputDeviceType)5, 0, 0, 0.0f, 0);
    if (idx != (unsigned __int64)-1) {
        info.port = idx;
        Registry()->AddCallback(MCInputSignalChangedCb, info);
    } else {
        info.port = idx;
        Registry()->RemoveCallback(MCInputSignalChangedCb, info);
    }
    index = idx;
}

void CMotionControllerInputDevice::Update()
{
    if (index != (unsigned __int64)-1 && CSysMotionController::Update(index) == eMCInputDeviceInvalid)
        SetIndex((unsigned __int64)-1);
}

void CMotionControllerInputDevice::EnableMotor(const CTable<float> &leftamps, const CTable<float> &rightamps) const
{
    if (index != (unsigned __int64)-1)
        CSysMotionController::EnableMotor(index, leftamps, rightamps);
}

void CMotionControllerInputDevice::DisableMotor() const
{
    if (index != (unsigned __int64)-1)
        CSysMotionController::DisableMotor(index);
}

unsigned __int64 CMotionControllerInputDevice::InputID(CSymbol64 name) const { return kMCInputRemap->InputID(name); }
CSymbol64 CMotionControllerInputDevice::InputName(unsigned __int64 inputid) const { return kMCInputRemap->InputName(inputid); }
unsigned __int64 CMotionControllerInputDevice::InputCount() const { return kMCInputRemap->InputCount(); }

float CMotionControllerInputDevice::InputState(unsigned __int64 input) const
{
    if (input != (unsigned __int64)-1 && Valid())
        return state.inputs[input];
    return 0.0f;
}

void CMotionControllerInputDevice::MCInputSignalChangedCb(const SInputCallbackInfo &info)
{
    const unsigned __int64 port = info.port;
    CInputDeviceSet *set = CGlobal<CInputDeviceSet, 0>::Instance();
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (set->motioncontrollers[i].index == port) {
            CMotionControllerInputDevice *device = &set->motioncontrollers[i];
            if (device)
                device->state.inputs[info.inputsignal] = info.signalval;
            return;
        }
    }
}
}
namespace NRadEngine {

}
namespace NRadEngine {

}

namespace NRadEngine {
void CInputDeviceSet::AssignDevices(CFlagsT<unsigned int, 1> validports, void *devices, unsigned __int64 max, unsigned __int64 typesize)
{
    CFlagsT<unsigned int, 1> empty(0);
    CFlagsT<unsigned int, 1> allocated(0);
    for (unsigned __int64 i = 0; i < max; ++i) {
        CInputDevice &device = *(CInputDevice *)((char *)devices + i * typesize);
        if (device.Valid()) {
            active.Grow(&device);
            allocated.Set_(device.Index());
        } else {
            empty.Set_(i);
        }
    }
    validports.ClearF(allocated);
    for (unsigned __int64 i = validports.NextTrue(0); i != (unsigned __int64)-1; i = validports.NextTrue(i + 1)) {
        const unsigned __int64 slot = empty.NextTrue(0);
        RAD_ASSERT(slot != (unsigned __int64)-1);
        empty.Clear_(slot);
        CInputDevice &device = *(CInputDevice *)((char *)devices + slot * typesize);
        device.SetIndex(i);
        active.Grow(&device);
    }
}
}

namespace NRadEngine {
void CInputDeviceSet::Initialize()
{
    kGamepadInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kMCInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kMouseInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kTouchPadInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kMotionInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kKeyboardInputRemap = RAD_NEW_IN_(CMemoryContext::Current(), CInputRemap)();
    kGamepadInputRemap->Initialize(kGamepadInputNames, sizeof(kGamepadInputNames) / sizeof(kGamepadInputNames[0]));
    kMCInputRemap->Initialize(kMCInputNames, sizeof(kMCInputNames) / sizeof(kMCInputNames[0]));
    kMouseInputRemap->Initialize(kMouseInputNames, sizeof(kMouseInputNames) / sizeof(kMouseInputNames[0]));
    kTouchPadInputRemap->Initialize(kTouchPadInputNames, sizeof(kTouchPadInputNames) / sizeof(kTouchPadInputNames[0]));
    kKeyboardInputRemap->Initialize(kKeyboardInputNames, sizeof(kKeyboardInputNames) / sizeof(kKeyboardInputNames[0]));
    kMotionInputRemap->Initialize(kMotionInputNames, sizeof(kMotionInputNames) / sizeof(kMotionInputNames[0]));
    CSysMotionController::Initialize();
#ifndef RadProj_DisableGamepad_
    CSysGamepad::Initialize();
#endif
    CSysKeyboard::Initialize();
#ifndef RadProj_DisableMouse_
    CSysMouse::Initialize();
#endif
    CSysTouchPad::Initialize();
    CSysMotion::Initialize();
}
}

namespace NRadEngine {
void CInputDeviceSet::Shutdown()
{
    CSysMotionController::Shutdown();
#ifndef RadProj_DisableGamepad_
    CSysGamepad::Shutdown();
#endif
    CSysKeyboard::Shutdown();
#ifndef RadProj_DisableMouse_
    CSysMouse::Shutdown();
#endif
    CSysTouchPad::Shutdown();
    CSysMotion::Shutdown();
    kGamepadInputRemap->Shutdown();
    kMCInputRemap->Shutdown();
    kMouseInputRemap->Shutdown();
    kTouchPadInputRemap->Shutdown();
    kKeyboardInputRemap->Shutdown();
    kMotionInputRemap->Shutdown();
    RAD_DELETE(kGamepadInputRemap);
    RAD_DELETE(kMCInputRemap);
    RAD_DELETE(kMouseInputRemap);
    RAD_DELETE(kTouchPadInputRemap);
    RAD_DELETE(kMotionInputRemap);
    RAD_DELETE(kKeyboardInputRemap);
}
}
namespace NRadEngine {

void CInputDeviceSet::Update()
{
    for (unsigned __int64 i = 0, n = active.Used(); i < n; ++i)
        active[i]->Update();
}
}

namespace NRadEngine {
void CInputDeviceSet::ToolsModeUpdate(int *extwinhandle) {
    const unsigned __int64 numactive = active.Used();
    for (unsigned __int64 i = 0; i < numactive; ++i)
        active[i]->ToolsModeUpdate(extwinhandle);
}
}

namespace NRadEngine {
void CInputDeviceSet::Enumerate()
{
    active.RemoveAll();
    AssignDevices<CMotionControllerInputDevice, 8>(motioncontrollers);
    AssignDevices<CGamepadInputDevice, 8>(gamepads);
    AssignDevices<CKeyboardInputDevice, 8>(keyboards);
    AssignDevices<CMouseInputDevice, 8>(mice);
    AssignDevices<CTouchPadInputDevice, 2>(touchpads);
    AssignDevices<CMotionInputDevice, 1>(motions);
}
}
namespace NRadEngine {

unsigned __int64 CInputDeviceSet::NumValidMCs()
{
    unsigned __int64 count = 0;
    for (unsigned __int64 i = 0; i < 8; ++i)
        if (motioncontrollers[i].Valid())
            ++count;
    return count;
}
}
namespace NRadEngine {

const CInputRemap *CInputDeviceSet::InputRemap(CSymbol64 devicetype)
{
    if (devicetype.value == RAD_SYM("Gamepad").value)
        return kGamepadInputRemap;
    if (devicetype.value == RAD_SYM("MC").value)
        return kMCInputRemap;
    if (devicetype.value == RAD_SYM("Mouse").value)
        return kMouseInputRemap;
    if (devicetype.value == RAD_SYM("TouchPad").value)
        return kTouchPadInputRemap;
    if (devicetype.value == RAD_SYM("Motion").value)
        return kMotionInputRemap;
    if (devicetype.value == RAD_SYM("Keyboard").value)
        return kKeyboardInputRemap;
    return 0;
}

unsigned __int64 CInputDeviceSet::DeviceIdx(CSymbol64 devicetype)
{
    if (devicetype.value == RAD_SYM("Gamepad").value)
        return 0;
    if (devicetype.value == RAD_SYM("MC").value)
        return 1;
    if (devicetype.value == RAD_SYM("Keyboard").value)
        return 2;
    if (devicetype.value == RAD_SYM("Mouse").value)
        return 3;
    if (devicetype.value == RAD_SYM("TouchPad").value)
        return 4;
    if (devicetype.value == RAD_SYM("Motion").value)
        return 5;
    return (unsigned __int64)-1;
}

inline CFlagsT<unsigned int, 1> CMotionControllerInputDevice::PortsValid() { return CSysMotionController::PortsValid(); }
inline CFlagsT<unsigned int, 1> CGamepadInputDevice::PortsValid()
{
    CSysGamepad::CountGamepads();
    return CSysGamepad::PortsValid();
}
inline CFlagsT<unsigned int, 1> CKeyboardInputDevice::PortsValid() { return CSysKeyboard::PortsValid(); }
inline CFlagsT<unsigned int, 1> CMouseInputDevice::PortsValid() { return CSysMouse::PortsValid(); }
inline CFlagsT<unsigned int, 1> CMotionInputDevice::PortsValid() { return CSysMotion::PortsValid(); }
inline CFlagsT<unsigned int, 1> CTouchPadInputDevice::PortsValid()
{
    CSysTouchPad::CountTouchPads();
    return CSysTouchPad::PortsValid();
}

}

namespace NRadEngine {
const char *kInputDeviceTypeNames[6] = {"gamepad", "mc", "keyboard", "mouse", "touchpad", "motion"};
}
