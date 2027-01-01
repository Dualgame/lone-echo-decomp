#pragma once

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { enum EMouseInputResult : int; }
namespace NRadEngine {
enum EMouseInputResult : int { eMouseInputOk = 0, eMouseInputDeviceInvalid = 1, eMouseInputNotInitialized = 2, eMouseInputQueryFailed = 3, eMouseInputInvalidParameter = 4 };
}
namespace NRadEngine {
enum EMouseInput : int { eMouseXAxis = 0, eMouseYAxis = 1, eMouseWheel = 2, eMouseWheelH = 3, eMouseXAbsolute = 4, eMouseYAbsolute = 5, eMouseLeftButton = 6, eMouseRightButton = 7, eMouseCenterButton = 8, eMouseExtraButton1 = 9, eMouseExtraButton2 = 10, eMouseInputCount = 11, eMouseInvalidInput = 65535 };
}
namespace NRadEngine {
struct SMouseState {
public:
    unsigned __int64 portindex;
    float inputs[11];
    unsigned int padding;
    SMouseState();
};
}
static_assert(sizeof(::NRadEngine::SMouseState) == 56, "sizeof NRadEngine::SMouseState");
static_assert(offsetof(::NRadEngine::SMouseState, portindex) == 0, "offsetof NRadEngine::SMouseState::portindex");
static_assert(offsetof(::NRadEngine::SMouseState, inputs) == 8, "offsetof NRadEngine::SMouseState::inputs");
static_assert(offsetof(::NRadEngine::SMouseState, padding) == 52, "offsetof NRadEngine::SMouseState::padding");
namespace NRadEngine {
class CSysMouse {
public:
    static void Initialize();
    static void Shutdown();
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static unsigned __int64 CountMice();
    static ::NRadEngine::EMouseInputResult Update(unsigned __int64, int *);
    static float ButtonThreshold();
    static void SetCooperativeLevel(unsigned __int64, int *, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSysMouse) == 1, "sizeof NRadEngine::CSysMouse");

namespace NRadEngine {
inline SMouseState::SMouseState() : portindex(static_cast<unsigned __int64>(-1)), padding(0) {
    for (unsigned __int64 i = 0; i < 11; ++i)
        inputs[i] = 0.0f;
}
}

inline unsigned __int64 NRadEngine::CSysMouse::NumPorts() { return 7; }
