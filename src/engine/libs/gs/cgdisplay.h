#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/gs/cgrendertarget.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { enum EWindowMode : int; }
namespace NRadEngine { struct SGDisplay; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CGDisplay : public ::NRadEngine::CGRenderTarget {
public:
    unsigned __int64 targetidx = 0;
    int *handle = nullptr;
    unsigned __int64 nonfswidth = 0;
    unsigned __int64 nonfsheight = 0;
    ::NRadEngine::SGRenderTarget displaytargets[1];
    ::NRadEngine::SGRenderTarget srgbtargets[1];
    ::NRadEngine::SGDisplay display;
    ::NRadEngine::EWindowMode wndmode = (::NRadEngine::EWindowMode)0;
    unsigned int displayidx = 0;
    ::NRadEngine::SGDisplayMode currdisplaymode;
    virtual ~CGDisplay() { RAD_ASSERT(display.IsNull());}
    int *Handle() const;
    float AspectRatio() const;
    ::NRadEngine::EWindowMode WindowMode() const;
    ::NRadEngine::SGDisplay & Display();
    const ::NRadEngine::SGDisplay & Display() const;
    virtual int Initialize(int *, ::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, ::NRadEngine::EWindowMode);
    virtual int Destroy();
    virtual int Resize(unsigned __int64 &, unsigned __int64 &, ::NRadEngine::EWindowMode);
    virtual void Present();
    virtual unsigned int NeedsResize(unsigned __int64, unsigned __int64, ::NRadEngine::EWindowMode) const;
};
}
static_assert(sizeof(::NRadEngine::CGDisplay) == 336, "sizeof NRadEngine::CGDisplay");
static_assert(offsetof(::NRadEngine::CGDisplay, targetidx) == 224, "offsetof NRadEngine::CGDisplay::targetidx");
static_assert(offsetof(::NRadEngine::CGDisplay, handle) == 232, "offsetof NRadEngine::CGDisplay::handle");
static_assert(offsetof(::NRadEngine::CGDisplay, nonfswidth) == 240, "offsetof NRadEngine::CGDisplay::nonfswidth");
static_assert(offsetof(::NRadEngine::CGDisplay, nonfsheight) == 248, "offsetof NRadEngine::CGDisplay::nonfsheight");
static_assert(offsetof(::NRadEngine::CGDisplay, displaytargets) == 256, "offsetof NRadEngine::CGDisplay::displaytargets");
static_assert(offsetof(::NRadEngine::CGDisplay, srgbtargets) == 264, "offsetof NRadEngine::CGDisplay::srgbtargets");
static_assert(offsetof(::NRadEngine::CGDisplay, display) == 272, "offsetof NRadEngine::CGDisplay::display");
static_assert(offsetof(::NRadEngine::CGDisplay, wndmode) == 312, "offsetof NRadEngine::CGDisplay::wndmode");
static_assert(offsetof(::NRadEngine::CGDisplay, displayidx) == 316, "offsetof NRadEngine::CGDisplay::displayidx");
static_assert(offsetof(::NRadEngine::CGDisplay, currdisplaymode) == 320, "offsetof NRadEngine::CGDisplay::currdisplaymode");
namespace NRadEngine {
inline const SGDisplay & CGDisplay::Display() const { return display; }
inline EWindowMode CGDisplay::WindowMode() const { return wndmode; }
}
