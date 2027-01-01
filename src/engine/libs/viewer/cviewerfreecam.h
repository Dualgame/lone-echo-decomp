#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/viewer/cviewercamera.h"
#include <stddef.h>
namespace NRadEngine { class CInputListener; }
namespace NRadEngine {
class CViewerFreeCam : public ::NRadEngine::CViewerCamera {
public:
    ::NRadEngine::CInputListener input;
    ::NRadEngine::CTimer timer;
    float speedmultiplier;
    ::NRadEngine::SPad<4> padding;
protected:
    void BindInput(::NRadEngine::CInputListener &);
    void HandleInput(::NRadEngine::CInputListener &);
public:
    CViewerFreeCam(unsigned int);
    virtual void Update(unsigned int);
    void SetCameraSpeed(float);
};
}
static_assert(sizeof(::NRadEngine::CViewerFreeCam) == 344, "sizeof NRadEngine::CViewerFreeCam");
static_assert(offsetof(::NRadEngine::CViewerFreeCam, input) == 160, "offsetof NRadEngine::CViewerFreeCam::input");
static_assert(offsetof(::NRadEngine::CViewerFreeCam, timer) == 304, "offsetof NRadEngine::CViewerFreeCam::timer");
static_assert(offsetof(::NRadEngine::CViewerFreeCam, speedmultiplier) == 336, "offsetof NRadEngine::CViewerFreeCam::speedmultiplier");
static_assert(offsetof(::NRadEngine::CViewerFreeCam, padding) == 340, "offsetof NRadEngine::CViewerFreeCam::padding");

inline void NRadEngine::CViewerFreeCam::SetCameraSpeed(float speed) { speedmultiplier = speed; }
