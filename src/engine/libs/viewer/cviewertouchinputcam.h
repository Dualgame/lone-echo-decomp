#pragma once

#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/viewer/cviewertrackballcam.h"
#include <stddef.h>
namespace NRadEngine { class CInputListener; }
namespace NRadEngine {
class CViewerTouchInputCam : public ::NRadEngine::CViewerTrackballCam {
public:
    unsigned __int64 touchidx;
    ::NRadEngine::CInputListener input;
    float ldist;
    unsigned int _pad;
protected:
    void BindInput(::NRadEngine::CInputListener &);
    void HandleInput(::NRadEngine::CInputListener &);
public:
    CViewerTouchInputCam(unsigned int);
    virtual void Update(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CViewerTouchInputCam) == 384, "sizeof NRadEngine::CViewerTouchInputCam");
static_assert(offsetof(::NRadEngine::CViewerTouchInputCam, touchidx) == 224, "offsetof NRadEngine::CViewerTouchInputCam::touchidx");
static_assert(offsetof(::NRadEngine::CViewerTouchInputCam, input) == 232, "offsetof NRadEngine::CViewerTouchInputCam::input");
static_assert(offsetof(::NRadEngine::CViewerTouchInputCam, ldist) == 376, "offsetof NRadEngine::CViewerTouchInputCam::ldist");
static_assert(offsetof(::NRadEngine::CViewerTouchInputCam, _pad) == 380, "offsetof NRadEngine::CViewerTouchInputCam::_pad");
