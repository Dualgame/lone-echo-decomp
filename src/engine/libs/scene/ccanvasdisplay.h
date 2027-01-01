#pragma once

#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/scene/ccanvas.h"
#include <stddef.h>
namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { enum EWindowMode : int; }
namespace NRadEngine { class CGDisplay; }
namespace NRadEngine {
class CCanvasDisplay : public ::NRadEngine::CCanvas {
public:
    ::NRadEngine::CGDisplay display;
    ::NRadEngine::EMSAAMode msaamode;
    ::NRadEngine::ESplitScreenMode splitscreenmode;
protected:
    virtual int InitializeDisplay(int *, const ::NRadEngine::CEngineConfig &, ::NRadEngine::CGRenderTarget * &);
    virtual int DestroyDisplay();
public:
    CCanvasDisplay();
    virtual ~CCanvasDisplay() {}
    virtual int Resize(unsigned __int64 &, unsigned __int64 &, ::NRadEngine::EWindowMode);
    virtual unsigned int NeedsResize(unsigned __int64, unsigned __int64, ::NRadEngine::EWindowMode);
    virtual CGDisplay *Display() { return &display; }
    ::NRadEngine::CGDisplay & Display_();
};
}
static_assert(sizeof(::NRadEngine::CCanvasDisplay) == 61040, "sizeof NRadEngine::CCanvasDisplay");
static_assert(offsetof(::NRadEngine::CCanvasDisplay, display) == 60696, "offsetof NRadEngine::CCanvasDisplay::display");
static_assert(offsetof(::NRadEngine::CCanvasDisplay, msaamode) == 61032, "offsetof NRadEngine::CCanvasDisplay::msaamode");
static_assert(offsetof(::NRadEngine::CCanvasDisplay, splitscreenmode) == 61036, "offsetof NRadEngine::CCanvasDisplay::splitscreenmode");

namespace NRadEngine {
inline CCanvasDisplay::CCanvasDisplay() : msaamode((EMSAAMode)0), splitscreenmode((ESplitScreenMode)0) {}
}

namespace NRadEngine {
}

namespace NRadEngine {
}
