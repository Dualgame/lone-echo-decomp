#include "gs/cgdisplay.h"
#include "gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgs.h"
#include "gs/gstypes.h"
#include "error/cerrmsg.h"
#include "gs/gstypes_win7.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
int CGDisplay::Initialize(int *hwnd, CSymbol64 name_, unsigned __int64 width_, unsigned __int64 height_, EWindowMode mode)
{
    name = name_;
    wndmode = mode;
    if (wndmode != 0) {
        nonfswidth = width_;
        nonfsheight = height_;
    }
    format = eR8G8B8A8eUNORM;
    currdisplaymode = CGRenderConfig::TargetFSDisplayMode();
    width = width_;
    height = height_;
    display = CGSurfaceManager::CreateDisplay(hwnd, width, height, memsize, format, wndmode);
    if (display.IsNull())
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 61, RAD_SYM("GS: Failed creating COM interface")));

    for (unsigned __int64 i = 0; i < 1; ++i) {
        displaytargets[i] = CGSurfaceManager::CreateRenderTargetFromDisplay(display, i, eR8G8B8A8eUNORM, name.String());
        if (displaytargets[i].IsNull())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 72, RAD_SYM("RAD:CODE ERROR"), "Failed to create display render targets");
        srgbtargets[i] = CGSurfaceManager::CreateRenderTargetFromDisplay(display, i, eR8G8B8A8eSRGB, name.String());
        if (srgbtargets[i].IsNull())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 77, RAD_SYM("RAD:CODE ERROR"), "Failed to create display render targets");
    }
    rt = displaytargets[0];
    srgbtarget = srgbtargets[0];
    handle = hwnd;
    return 0;
}
}

namespace NRadEngine {
int CGDisplay::Destroy() {
    CGSurfaceManager::DestroyRenderTarget(displaytargets[0]);
    displaytargets[0] = SGRenderTarget();
    CGSurfaceManager::DestroyRenderTarget(srgbtargets[0]);
    srgbtargets[0] = SGRenderTarget();
    CGSurfaceManager::DestroyDisplay(display);
    rt = SGRenderTarget();
    memsize = 0;
    return 0;
}
}

namespace NRadEngine {
static unsigned int DisplayModeDiffers(const SGDisplayMode & a, const SGDisplayMode & b)
{
    return a.width != b.width || a.height != b.height || a.refreshnumerator != b.refreshnumerator
        || a.refreshdenominator != b.refreshdenominator;
}

int CGDisplay::Resize(unsigned __int64 & nwidth, unsigned __int64 & nheight, EWindowMode nwndmode)
{
    if (nwndmode != eWindowed)
    {
        if (wndmode == eWindowed)
        {
            nonfswidth = width;
            nonfsheight = height;
        }
    }
    else if (wndmode != eWindowed)
    {
        nwidth = nonfswidth;
        nheight = nonfsheight;
    }

    unsigned int displayindex = CGRenderConfig::DisplayIndex();

    if (wndmode != nwndmode || width != nwidth || height != nheight || displayidx != displayindex
        || DisplayModeDiffers(currdisplaymode, CGRenderConfig::TargetFSDisplayMode()))
    {
        wndmode = nwndmode;
        width = nwidth;
        height = nheight;
        displayidx = displayindex;
        currdisplaymode = CGRenderConfig::TargetFSDisplayMode();

        CGSurfaceManager::DestroyRenderTarget(displaytargets[0]);
        CGSurfaceManager::DestroyRenderTarget(srgbtargets[0]);

        memsize = 0;
        CGSurfaceManager::ResizeDisplay(display, width, height, memsize, targetidx, format, wndmode, handle);

        if (display.data == nullptr)
        {
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 152,
                                              RAD_SYM("RAD:CODE ERROR"), "Failed to resize the display's swap chain");
        }

        for (unsigned __int64 i = 0; i < 1; i++)
        {
            displaytargets[i] = CGSurfaceManager::CreateRenderTargetFromDisplay(display, i, eR8G8B8A8eUNORM, name.String());
            if (displaytargets[i].data == nullptr)
            {
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 160,
                                                  RAD_SYM("RAD:CODE ERROR"), "Failed to create display render targets");
            }
            srgbtargets[i] = CGSurfaceManager::CreateRenderTargetFromDisplay(display, i, eR8G8B8A8eSRGB, name.String());
            if (srgbtargets[i].data == nullptr)
            {
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdisplay.cpp", 166,
                                                  RAD_SYM("RAD:CODE ERROR"), "Failed to create display render targets");
            }
        }

        rt = displaytargets[0];
        srgbtarget = srgbtargets[0];
        nwidth = width;
        nheight = height;
    }

    return 0;
}
}

namespace NRadEngine {
void CGDisplay::Present()
{
    if (display.data == nullptr)
        return;

    targetidx = CGSurfaceManager::PresentDisplay(display, targetidx, wndmode);

    rt = displaytargets[targetidx];
    srgbtarget = srgbtargets[targetidx];
}
}

namespace NRadEngine {
unsigned int CGDisplay::NeedsResize(unsigned __int64 nwidth, unsigned __int64 nheight, EWindowMode nwndmode) const
{
    if (width != nwidth || height != nheight || wndmode != nwndmode || displayidx != CGRenderConfig::DisplayIndex())
        return 1;

    SGDisplayMode targetmode = CGRenderConfig::TargetFSDisplayMode();
    if (targetmode.width == 0 || targetmode.height == 0) {
        if (currdisplaymode.width != targetmode.width || currdisplaymode.height != targetmode.height ||
            currdisplaymode.refreshnumerator != targetmode.refreshnumerator ||
            currdisplaymode.refreshdenominator != targetmode.refreshdenominator)
            targetmode = CGS::GetBestDisplayMode(CGRenderConfig::DisplayIndex());
    }
    if (currdisplaymode.width != targetmode.width || currdisplaymode.height != targetmode.height ||
        currdisplaymode.refreshnumerator != targetmode.refreshnumerator ||
        currdisplaymode.refreshdenominator != targetmode.refreshdenominator)
        return 1;
    return 0;
}
}
