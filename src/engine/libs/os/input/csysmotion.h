#pragma once

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { enum EMotionInputResult : int; }
namespace NRadEngine {
enum EMotionInputResult : int { eMotionInputOk = 0, eMotionInputDeviceInvalid = 1, eMotionInputQueryFailed = 2, eMotionInputInvalidParameter = 3 };
}
namespace NRadEngine {
enum EMotionInput : int { eMotionAccelX = 0, eMotionAccelY = 1, eMotionAccelZ = 2, eMotionAngularVelX = 3, eMotionAngularVelY = 4, eMotionAngularVelZ = 5, eMotionOrientationX = 6, eMotionOrientationY = 7, eMotionOrientationZ = 8, eMotionOrientationW = 9, eMotionInputCount = 10 };
}
namespace NRadEngine {
struct SMotionState {
public:
    unsigned __int64 portindex;
    float inputs[10];
    SMotionState();
};
}
static_assert(sizeof(::NRadEngine::SMotionState) == 48, "sizeof NRadEngine::SMotionState");
static_assert(offsetof(::NRadEngine::SMotionState, portindex) == 0, "offsetof NRadEngine::SMotionState::portindex");
static_assert(offsetof(::NRadEngine::SMotionState, inputs) == 8, "offsetof NRadEngine::SMotionState::inputs");
namespace NRadEngine {
class CSysMotion {
public:
    static void Initialize();
    static void Shutdown();
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static unsigned __int64 CountMotions();
    static ::NRadEngine::EMotionInputResult Update(unsigned __int64);
    static float ButtonThreshold();
};
}
static_assert(sizeof(::NRadEngine::CSysMotion) == 1, "sizeof NRadEngine::CSysMotion");

#include "engine/libs/essentials/utils.h"
inline NRadEngine::SMotionState::SMotionState() : portindex(0xffffffffffffffff) {}

inline unsigned __int64 NRadEngine::CSysMotion::CountMotions() { return 0; }
inline unsigned __int64 NRadEngine::CSysMotion::NumPorts() { return 0; }
