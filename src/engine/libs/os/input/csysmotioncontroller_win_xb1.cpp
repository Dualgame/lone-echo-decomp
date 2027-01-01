#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "os/input/csysmotioncontroller.h"
#include "os/input/csysinputcallbackregistry.h"
#include "containers/cflags.h"
#include "essentials/callocator.h"
#include "containers/cstackallocator.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "numerics/cmath.h"
#include "os/thread/csysthread.h"
#include "threading/cthreaddata.h"
#include "essentials/cglobal.h"
#include "vr/cvr.h"
#pragma warning(disable: 4100)

namespace NRadEngine {

static SMotionControllerState gMCState[1];

void CSysMotionController::Initialize() {}

}

namespace NRadEngine {
void CSysMotionController::Shutdown() {}
}
namespace NRadEngine {

unsigned int CSysMotionController::PortValid(unsigned __int64 portidx) { return portidx < 1; }

CFlagsT<unsigned int, 1> CSysMotionController::PortsValid() {
    CFlagsT<unsigned int, 1> valid;
    valid.flags[0] = 1;
    return valid;
}

}
namespace NRadEngine {
EMCInputResult CSysMotionController::Update(unsigned __int64 portidx) {
    SMotionControllerState curstate;
    CMemory::Fill(&curstate, 0, sizeof(curstate));
    curstate.inputs[0] = CVR::FaceButton1();
    curstate.inputs[1] = CVR::FaceButton2();
    curstate.inputs[2] = CVR::FaceButton3();
    curstate.inputs[3] = CVR::FaceButton4();
    curstate.inputs[4] = CVR::LeftAnalogStickClick();
    curstate.inputs[5] = CVR::RightAnalogStickClick();
    curstate.inputs[6] = CVR::LeftAnalogStickX();
    curstate.inputs[7] = CVR::LeftAnalogStickY();
    curstate.inputs[8] = CVR::RightAnalogStickX();
    curstate.inputs[9] = CVR::RightAnalogStickY();
    curstate.inputs[10] = CVR::LeftShoulder2Digital();
    curstate.inputs[11] = CVR::RightShoulder2Digital();
    curstate.inputs[12] = CVR::LeftShoulderDigital();
    curstate.inputs[13] = CVR::RightShoulderDigital();
    curstate.inputs[14] = CVR::FaceButton1Gesture();
    curstate.inputs[15] = CVR::FaceButton2Gesture();
    curstate.inputs[16] = CVR::FaceButton3Gesture();
    curstate.inputs[17] = CVR::FaceButton4Gesture();
    curstate.inputs[18] = CVR::LeftAnalogStickGesture();
    curstate.inputs[19] = CVR::RightAnalogStickGesture();
    curstate.inputs[20] = CVR::LeftAnalogStickGestureThumbUp();
    curstate.inputs[21] = CVR::RightAnalogStickGestureThumbUp();
    curstate.inputs[22] = CVR::LeftShoulder2Gesture();
    curstate.inputs[23] = CVR::RightShoulder2Gesture();
    curstate.inputs[24] = CVR::LeftShoulder2Point();
    curstate.inputs[25] = CVR::RightShoulder2Point();
    curstate.inputs[26] = CVR::EnterButton();
    SInputCallbackInfo cbinfo(eMotionController, portidx, 0, 0.0f, nullptr);
    for (unsigned __int64 i = 0; i < 28; ++i) {
        if (CMath::FuzzyCmpNE(gMCState[portidx].inputs[i], curstate.inputs[i], 4.76837158203125e-07f)) {
            cbinfo.signalval = curstate.inputs[i];
            cbinfo.inputsignal = i;
            CGlobal<CSysInputCallbackRegistry>::Instance()->SendCallback(cbinfo);
            gMCState[portidx].inputs[i] = curstate.inputs[i];
        }
    }
    return eMCInputOk;
}
}
namespace NRadEngine {
void CSysMotionController::EnableMotor(unsigned __int64 portidx, const CTable<float> &leftmotoramps,
                                       const CTable<float> &rightmotoramps) {
    CThreadData<CStackAllocator, 0> tempalloc;
    CMemParmsT<unsigned __int64> ltparms(leftmotoramps.Used(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CMemParmsT<unsigned __int64> rtparms(rightmotoramps.Used(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<unsigned char> left(ltparms);
    CTable<unsigned char> right(rtparms);
    for (unsigned __int64 i = 0; i < leftmotoramps.Used(); ++i)
        left.Grow((unsigned char)(unsigned int)(leftmotoramps[i] * 255.0f));
    for (unsigned __int64 i = 0; i < rightmotoramps.Used(); ++i)
        right.Grow((unsigned char)(unsigned int)(rightmotoramps[i] * 255.0f));
    CVR::LeftHandBufferedVibration(left);
    CVR::RightHandBufferedVibration(right);
}
}
namespace NRadEngine {
void CSysMotionController::DisableMotor(unsigned __int64 portidx) {
    CTable<unsigned char> samples;
    CVR::LeftHandBufferedVibration(samples);
    CVR::RightHandBufferedVibration(samples);
}
}
