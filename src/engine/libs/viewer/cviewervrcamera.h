#pragma once

#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/viewer/cviewercamera.h"
#include <stddef.h>
namespace NRadEngine { class CInputListener; }
namespace NRadEngine {
class CViewerVRCamera : public ::NRadEngine::CViewerCamera {
public:
    ::NRadEngine::CInputListener input;
    ::NRadEngine::CTimer timer;
    float speedmultiplier;
    ::NRadEngine::CTransfQS vrtransf;
    ::NRadEngine::C3Vector cameraoffset;
protected:
    void BindInput(::NRadEngine::CInputListener &);
    void HandleInput(::NRadEngine::CInputListener &);
    void UpdateVRTransform();
public:
    CViewerVRCamera(unsigned int);
    virtual void Update(unsigned int);
    void SetCameraSpeed(float);
};
}
static_assert(sizeof(::NRadEngine::CViewerVRCamera) == 400, "sizeof NRadEngine::CViewerVRCamera");
static_assert(offsetof(::NRadEngine::CViewerVRCamera, input) == 160, "offsetof NRadEngine::CViewerVRCamera::input");
static_assert(offsetof(::NRadEngine::CViewerVRCamera, timer) == 304, "offsetof NRadEngine::CViewerVRCamera::timer");
static_assert(offsetof(::NRadEngine::CViewerVRCamera, speedmultiplier) == 336, "offsetof NRadEngine::CViewerVRCamera::speedmultiplier");
static_assert(offsetof(::NRadEngine::CViewerVRCamera, vrtransf) == 340, "offsetof NRadEngine::CViewerVRCamera::vrtransf");
static_assert(offsetof(::NRadEngine::CViewerVRCamera, cameraoffset) == 388, "offsetof NRadEngine::CViewerVRCamera::cameraoffset");
