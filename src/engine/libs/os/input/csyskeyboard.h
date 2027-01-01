#pragma once

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { template <__int64 N0> class CFlagsN; }
namespace NRadEngine { enum EKeyboardInputResult : int; }
namespace NRadEngine { struct SKeyboardState; }
namespace NRadEngine { enum EKeyboardInput : int; }
namespace NRadEngine {
enum EKeyboardInputResult : int { eKeyboardInputOk = 0, eKeyboardInputDeviceInvalid = 1, eKeyboardInputNotInitialized = 2, eKeyboardInputQueryFailed = 3, eKeyboardInputInvalidParameter = 4 };
}
namespace NRadEngine {
enum EKeyboardInput : int { eKeyLeftShift = 0, eKeyRightShift = 1, eKeyLeftControl = 2, eKeyRightControl = 3, eKeyLeftAlt = 4, eKeyRightAlt = 5, eKeyLeftOS = 6, eKeyRightOS = 7, eKeyA = 8, eKeyB = 9, eKeyC = 10, eKeyD = 11, eKeyE = 12, eKeyF = 13, eKeyG = 14, eKeyH = 15, eKeyI = 16, eKeyJ = 17, eKeyK = 18, eKeyL = 19, eKeyM = 20, eKeyN = 21, eKeyO = 22, eKeyP = 23, eKeyQ = 24, eKeyR = 25, eKeyS = 26, eKeyT = 27, eKeyU = 28, eKeyV = 29, eKeyW = 30, eKeyX = 31, eKeyY = 32, eKeyZ = 33, eKey0 = 34, eKey1 = 35, eKey2 = 36, eKey3 = 37, eKey4 = 38, eKey5 = 39, eKey6 = 40, eKey7 = 41, eKey8 = 42, eKey9 = 43, eKeyEscape = 44, eKeyF1 = 45, eKeyF2 = 46, eKeyF3 = 47, eKeyF4 = 48, eKeyF5 = 49, eKeyF6 = 50, eKeyF7 = 51, eKeyF8 = 52, eKeyF9 = 53, eKeyF10 = 54, eKeyF11 = 55, eKeyF12 = 56, eKeyPrintScreen = 57, eKeyScrollLock = 58, eKeyPause = 59, eKeyTilde = 60, eKeyMinus = 61, eKeyEqual = 62, eKeyBackspace = 63, eKeyTab = 64, eKeyOpenBracket = 65, eKeyCloseBracket = 66, eKeyBackslash = 67, eKeyCapsLock = 68, eKeySemicolon = 69, eKeyApostrophe = 70, eKeyEnter = 71, eKeyComma = 72, eKeyPeriod = 73, eKeySlash = 74, eKeySpace = 75, eKeyApplication = 76, eKeyInsert = 77, eKeyDelete = 78, eKeyHome = 79, eKeyEnd = 80, eKeyPageUp = 81, eKeyPageDown = 82, eKeyUp = 83, eKeyDown = 84, eKeyLeft = 85, eKeyRight = 86, eKeyNumpadLock = 87, eKeyNumpadDivide = 88, eKeyNumpadMultiply = 89, eKeyNumpadSubtract = 90, eKeyNumpadAdd = 91, eKeyNumpadEnter = 92, eKeyNumpadPeriod = 93, eKeyNumpad0 = 94, eKeyNumpad1 = 95, eKeyNumpad2 = 96, eKeyNumpad3 = 97, eKeyNumpad4 = 98, eKeyNumpad5 = 99, eKeyNumpad6 = 100, eKeyNumpad7 = 101, eKeyNumpad8 = 102, eKeyNumpad9 = 103, eKeyUnknown = 104, eKeyboardInputCount = 105, eKeyboardInvalidInput = 65535 };
}
typedef ::NRadEngine::CFlagsN<105> NRadEngine_CFlagsN_105;
namespace NRadEngine {
template <> class CFlagsN<105> : public ::NRadEngine::CFlagsT<unsigned __int64,2> {
public:
};
}
static_assert(sizeof(::NRadEngine_CFlagsN_105) == 16, "sizeof NRadEngine_CFlagsN_105");
namespace NRadEngine {
struct SKeyboardState {
public:
    unsigned __int64 portindex;
    ::NRadEngine::CFlagsN<105> keys;
    SKeyboardState();
};
}
static_assert(sizeof(::NRadEngine::SKeyboardState) == 24, "sizeof NRadEngine::SKeyboardState");
static_assert(offsetof(::NRadEngine::SKeyboardState, portindex) == 0, "offsetof NRadEngine::SKeyboardState::portindex");
static_assert(offsetof(::NRadEngine::SKeyboardState, keys) == 8, "offsetof NRadEngine::SKeyboardState::keys");
namespace NRadEngine {
class CSysKeyboard {
public:
    static void Initialize();
    static void Shutdown();
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static unsigned __int64 CountKeyboards();
    static ::NRadEngine::EKeyboardInputResult GetState(unsigned __int64, ::NRadEngine::SKeyboardState &, int *);
    static void SetCooperativeLevel(unsigned __int64, int *, unsigned int);
    static unsigned int HasOnscreenKeyboard();
    static void StartOnscreenKeyboard(const char *, const char *, unsigned __int64);
    static unsigned int OnscreenKeyboardDone();
    static unsigned int OnscreenKeyboardResult(char *, unsigned __int64);
    static char GetAsciiCode(::NRadEngine::EKeyboardInput, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSysKeyboard) == 1, "sizeof NRadEngine::CSysKeyboard");

#include "engine/libs/essentials/utils.h"
inline NRadEngine::SKeyboardState::SKeyboardState() : portindex(0xffffffffffffffff) {}

inline unsigned int NRadEngine::CSysKeyboard::HasOnscreenKeyboard() { return 0; }
inline unsigned __int64 NRadEngine::CSysKeyboard::NumPorts() { return 7; }
inline unsigned int NRadEngine::CSysKeyboard::OnscreenKeyboardDone() { return 1; }
inline unsigned int NRadEngine::CSysKeyboard::OnscreenKeyboardResult(char *, unsigned __int64) { return 0; }
inline void NRadEngine::CSysKeyboard::StartOnscreenKeyboard(const char *, const char *, unsigned __int64) {}
