#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { enum EMCInputResult : int; }
namespace NRadEngine {
enum EMCInputResult : int { eMCInputOk = 0, eMCInputDeviceInvalid = 1, eMCInputNotInitialized = 2, eMCInputQueryFailed = 3, eMCInputInvalidParameter = 4 };
}
namespace NRadEngine {
enum EMCInput : int { eMCFaceButton1 = 0, eMCFaceButton2 = 1, eMCFaceButton3 = 2, eMCFaceButton4 = 3, eMCLeftStickButton = 4, eMCRightStickButton = 5, eMCLeftAnalogX = 6, eMCLeftAnalogY = 7, eMCRightAnalogX = 8, eMCRightAnalogY = 9, eMCLeftIndexTrigger = 10, eMCRightIndexTrigger = 11, eMCLeftHandTrigger = 12, eMCRightHandTrigger = 13, eMCGestureFaceButton1 = 14, eMCGestureFaceButton2 = 15, eMCGestureFaceButton3 = 16, eMCGestureFaceButton4 = 17, eMCGestureLeftStick = 18, eMCGestureRightStick = 19, eMCGestureThumbUpLeftStick = 20, eMCGestureThumbUpRightStick = 21, eMCGestureLeftIndexTrigger = 22, eMCGestureRightIndexTrigger = 23, eMCGestureLeftIndexPoint = 24, eMCGestureRightIndexPoint = 25, eMCStartButton = 26, eMCBackButton = 27, eMCInputCount = 28 };
}
namespace NRadEngine {
struct SMotionControllerState {
public:
    float inputs[28];
    unsigned int connected;
    ::NRadEngine::SPad<4> padding;
    SMotionControllerState();
};
}
static_assert(sizeof(::NRadEngine::SMotionControllerState) == 120, "sizeof NRadEngine::SMotionControllerState");
static_assert(offsetof(::NRadEngine::SMotionControllerState, inputs) == 0, "offsetof NRadEngine::SMotionControllerState::inputs");
static_assert(offsetof(::NRadEngine::SMotionControllerState, connected) == 112, "offsetof NRadEngine::SMotionControllerState::connected");
static_assert(offsetof(::NRadEngine::SMotionControllerState, padding) == 116, "offsetof NRadEngine::SMotionControllerState::padding");
namespace NRadEngine {
class CSysMotionController {
public:
    static void Initialize();
    static void Shutdown();
    static ::NRadEngine::EMCInputResult Update(unsigned __int64);
    static unsigned __int64 NumPorts();
    static unsigned int PortValid(unsigned __int64);
    static ::NRadEngine::CFlagsT<unsigned int,1> PortsValid();
    static unsigned __int64 CountMotionControllers();
    static void EnableMotor(unsigned __int64, const ::NRadEngine::CTable<float> &, const ::NRadEngine::CTable<float> &);
    static void DisableMotor(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CSysMotionController) == 1, "sizeof NRadEngine::CSysMotionController");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SMotionControllerState::SMotionControllerState() : connected(0) {}

inline unsigned __int64 NRadEngine::CSysMotionController::CountMotionControllers() { return 1; }
inline unsigned __int64 NRadEngine::CSysMotionController::NumPorts() { return 1; }
