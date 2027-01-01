#pragma once

#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/viewer/cviewertrackballcam.h"
#include <stddef.h>
namespace NRadEngine { class CInputListener; }
namespace NRadEngine {
class CViewerMayaInputCam : public ::NRadEngine::CViewerTrackballCam {
public:
    ::NRadEngine::C2Vector lpos;
    ::NRadEngine::CInputListener input;
    unsigned __int64 mouseidx;
    unsigned __int64 keyboardidx;
    unsigned int lstate;
    unsigned int _pad;
protected:
    void BindInput(::NRadEngine::CInputListener &);
    void HandleInput(::NRadEngine::CInputListener &);
public:
    CViewerMayaInputCam(unsigned int);
    unsigned int Tracking() const;
    virtual void Update(unsigned int);
    void SetViewport(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CViewerMayaInputCam) == 400, "sizeof NRadEngine::CViewerMayaInputCam");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, lpos) == 224, "offsetof NRadEngine::CViewerMayaInputCam::lpos");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, input) == 232, "offsetof NRadEngine::CViewerMayaInputCam::input");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, mouseidx) == 376, "offsetof NRadEngine::CViewerMayaInputCam::mouseidx");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, keyboardidx) == 384, "offsetof NRadEngine::CViewerMayaInputCam::keyboardidx");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, lstate) == 392, "offsetof NRadEngine::CViewerMayaInputCam::lstate");
static_assert(offsetof(::NRadEngine::CViewerMayaInputCam, _pad) == 396, "offsetof NRadEngine::CViewerMayaInputCam::_pad");
