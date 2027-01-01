#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { enum ETouchPadInputResult : int; }
namespace NRadEngine {
enum ETouchPadInputResult : int { eTouchPadInputOk = 0, eTouchPadInputDeviceInvalid = 1, eTouchPadInputQueryFailed = 2, eTouchPadInputInvalidParameter = 3 };
}
namespace NRadEngine {
enum ETouchPadInput : int { eTouchPadMaxPoints = 8, eTouchPadStateCount = 6, eTouchPadID0 = 0, eTouchPadX0 = 1, eTouchPadY0 = 2, eTouchPadDeltaX0 = 3, eTouchPadDeltaY0 = 4, eTouchPadPressure0 = 5, eTouchPadID1 = 6, eTouchPadX1 = 7, eTouchPadY1 = 8, eTouchPadDeltaX1 = 9, eTouchPadDeltaY1 = 10, eTouchPadPressure1 = 11, eTouchPadID2 = 12, eTouchPadX2 = 13, eTouchPadY2 = 14, eTouchPadDeltaX2 = 15, eTouchPadDeltaY2 = 16, eTouchPadPressure2 = 17, eTouchPadID3 = 18, eTouchPadX3 = 19, eTouchPadY3 = 20, eTouchPadDeltaX3 = 21, eTouchPadDeltaY3 = 22, eTouchPadPressure3 = 23, eTouchPadID4 = 24, eTouchPadX4 = 25, eTouchPadY4 = 26, eTouchPadDeltaX4 = 27, eTouchPadDeltaY4 = 28, eTouchPadPressure4 = 29, eTouchPadID5 = 30, eTouchPadX5 = 31, eTouchPadY5 = 32, eTouchPadDeltaX5 = 33, eTouchPadDeltaY5 = 34, eTouchPadPressure5 = 35, eTouchPadID6 = 36, eTouchPadX6 = 37, eTouchPadY6 = 38, eTouchPadDeltaX6 = 39, eTouchPadDeltaY6 = 40, eTouchPadPressure6 = 41, eTouchPadID7 = 42, eTouchPadX7 = 43, eTouchPadY7 = 44, eTouchPadDeltaX7 = 45, eTouchPadDeltaY7 = 46, eTouchPadPressure7 = 47, eTouchPadID8 = 48, eTouchPadX8 = 49, eTouchPadY8 = 50, eTouchPadDeltaX8 = 51, eTouchPadDeltaY8 = 52, eTouchPadPressure8 = 53, eTouchPadInputCount = 54 };
}
namespace NRadEngine {
struct STouchPadState {
public:
    unsigned __int64 portindex;
    float inputs[54];
    int handle;
    ::NRadEngine::SPad<4> pad;
    STouchPadState();
};
}
static_assert(sizeof(::NRadEngine::STouchPadState) == 232, "sizeof NRadEngine::STouchPadState");
static_assert(offsetof(::NRadEngine::STouchPadState, portindex) == 0, "offsetof NRadEngine::STouchPadState::portindex");
static_assert(offsetof(::NRadEngine::STouchPadState, inputs) == 8, "offsetof NRadEngine::STouchPadState::inputs");
static_assert(offsetof(::NRadEngine::STouchPadState, handle) == 224, "offsetof NRadEngine::STouchPadState::handle");
static_assert(offsetof(::NRadEngine::STouchPadState, pad) == 228, "offsetof NRadEngine::STouchPadState::pad");
namespace NRadEngine {
class CSysTouchPad {
public:
    static void Initialize();
    static void Shutdown();
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static unsigned int IsInputConnected(int);
    static unsigned __int64 CountTouchPads();
    static ::NRadEngine::ETouchPadInputResult Update(unsigned __int64);
    static float ButtonThreshold();
};
}
static_assert(sizeof(::NRadEngine::CSysTouchPad) == 1, "sizeof NRadEngine::CSysTouchPad");

namespace NRadEngine {
inline STouchPadState::STouchPadState() : portindex((unsigned __int64)-1), handle(-1), pad(0) {}
}
