#pragma once

#include "engine/libs/containers/ctable.h"
namespace NRadEngine { class CGRenderTargetManager; }
namespace NRadEngine { class CGDisplay; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { enum EEyeIdx : int; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CTransfQS; }
struct AkInitSettings;
struct AkPlatformInitSettings;
namespace NRadEngine {
enum EEyeIdx : int { eLeftEye = 0, eRightEye = 1 };
}
namespace NRadEngine {
class CVR {
public:
    static int Init();
    static void Shutdown();
    static unsigned int Initialized();
    static int InitGraphics(::NRadEngine::CGRenderTargetManager &, const ::NRadEngine::CGDisplay *);
    static void ShutdownGraphics();
    static void BeforeResize();
    static int Resize(::NRadEngine::C2iVector);
    static void UpdateTracking();
    static void BeginFrame();
    static void EndFrame();
    static void WaitForSubmission();
    static unsigned int Visible();
    static unsigned int ShouldRecenter();
    static unsigned int ShouldQuit();
    static unsigned int WearingHeadset();
    static unsigned int HeadsetConnected();
    static unsigned int DisplayLost();
    static unsigned int DeviceAvailable();
    static unsigned __int64 TrackerCount();
    static unsigned int TrackerConnected(unsigned __int64);
    static unsigned int TrackerTracking(unsigned __int64);
    static ::NRadEngine::C3Vector TrackerPosition(unsigned __int64);
    static ::NRadEngine::CQuaternion TrackerOrientation(unsigned __int64);
    static ::NRadEngine::CTransfQ TrackerPose(unsigned __int64);
    static ::NRadEngine::C3Vector TrackerLeveledPosition(unsigned __int64);
    static ::NRadEngine::CQuaternion TrackerLeveledOrientation(unsigned __int64);
    static ::NRadEngine::CTransfQ TrackerLeveledPose(unsigned __int64);
    static ::NRadEngine::CQuaternion Orientation();
    static ::NRadEngine::CQuaternion PrevOrientation();
    static ::NRadEngine::C3Vector Position();
    static ::NRadEngine::C3Vector PrevPosition();
    static ::NRadEngine::C3Vector AngularVelocity();
    static ::NRadEngine::C44Matrix Projection(::NRadEngine::EEyeIdx, float, float);
    static ::NRadEngine::C44Matrix CombinedProjection(float, float);
    static ::NRadEngine::C2iVector LeftRTSize();
    static ::NRadEngine::C2iVector RightRTSize();
    static ::NRadEngine::C2iVector RTSize();
    static ::NRadEngine::C2iVector RTSizeOverride();
    static void SetRTSizeOverride(::NRadEngine::C2iVector);
    static void RefreshRTSize();
    static unsigned int RTFormat();
    static float LeftEyeFovy();
    static float RightEyeFovy();
    static ::NRadEngine::C3Vector EyeOffset(::NRadEngine::EEyeIdx);
    static void CalibrateOrigin();
    static ::NRadEngine::SGRenderTarget RenderTarget();
    static ::NRadEngine::SGTexture RenderTargetTexture();
    static ::NRadEngine::SGRenderTarget HUDRenderTarget();
    static unsigned int HUDEnabled();
    static unsigned int HUDVisible();
    static void SetHUDVisible(unsigned int);
    static ::NRadEngine::CTransfQS HUDTransform();
    static void SetHUDTransform(const ::NRadEngine::CTransfQS &);
    static void ResetHUDTransform();
    static ::NRadEngine::C2iVector HUDSize();
    static ::NRadEngine::C3Vector LeftHandPos(unsigned int);
    static ::NRadEngine::C3Vector RightHandPos(unsigned int);
    static ::NRadEngine::C3Vector LeftHandDir();
    static ::NRadEngine::C3Vector RightHandDir();
    static float LeftShoulder2Digital();
    static float RightShoulder2Digital();
    static float LeftShoulderDigital();
    static float RightShoulderDigital();
    static float LeftShoulder2Analog();
    static float RightShoulder2Analog();
    static float LeftShoulderAnalog();
    static float RightShoulderAnalog();
    static float RightAnalogStickX();
    static float RightAnalogStickY();
    static float LeftAnalogStickX();
    static float LeftAnalogStickY();
    static float FaceButton1();
    static float FaceButton2();
    static float FaceButton3();
    static float FaceButton4();
    static float LeftAnalogStickClick();
    static float RightAnalogStickClick();
    static float EnterButton();
    static float LeftShoulder2Gesture();
    static float RightShoulder2Gesture();
    static float LeftShoulder2Point();
    static float RightShoulder2Point();
    static float FaceButton1Gesture();
    static float FaceButton2Gesture();
    static float FaceButton3Gesture();
    static float FaceButton4Gesture();
    static float LeftAnalogStickGesture();
    static float RightAnalogStickGesture();
    static float LeftAnalogStickGestureThumbUp();
    static float RightAnalogStickGestureThumbUp();
    static unsigned int ControllerCalibrated();
    static unsigned int ControllerConnected();
    static unsigned int LeftTouchConnected();
    static unsigned int RightTouchConnected();
    static ::NRadEngine::C3Vector LeftHandVel(float, unsigned int);
    static ::NRadEngine::C3Vector RightHandVel(float, unsigned int);
    static ::NRadEngine::C3Vector LeftHandAngularVel(float, unsigned int);
    static ::NRadEngine::C3Vector RightHandAngularVel(float, unsigned int);
    static ::NRadEngine::CQuaternion LeftHandOrientation(unsigned int);
    static ::NRadEngine::CQuaternion RightHandOrientation(unsigned int);
    static void LeftHandBufferedVibration(const ::NRadEngine::CTable<unsigned char> &);
    static void RightHandBufferedVibration(const ::NRadEngine::CTable<unsigned char> &);
    static double DeltaTime();
    static unsigned int EnableHeadTracking();
    static void SetEnableHeadTracking(unsigned int);
    static void DetectRiftHeadphones(::AkInitSettings &, ::AkPlatformInitSettings &);
};
}
static_assert(sizeof(::NRadEngine::CVR) == 1, "sizeof NRadEngine::CVR");
