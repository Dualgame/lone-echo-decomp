#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/cengine.h"
#include "os/csyswindow.h"
#include "numerics/cquad.h"
#include "essentials/cglobal.h"
#include "gui/cguicursor.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "os/input/csysinputcallbackregistry.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/nodesui/cspriteui.h"
#include "engine/libs/numerics/c3vector.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "numerics/cimvector.h"

namespace NRadEngine {
CGuiCursor::CGuiCursor()
    : xpos(0.0f), ypos(0.0f), clientx(0.0f), clienty(0.0f), leftclicked(0), centerclicked(0), rightclicked(0), extra1clicked(0), extra2clicked(0), leftclickedprev(0), justleftclicked(0)
{
    const CQuad texcoords(0.0f, 1.0f, 1.0f, 0.0f);
    const CQuad cursorquad(0.0f, -32.0f, 32.0f, 0.0f);
    sprite = RAD_NEW(CSpriteUI)(CSpriteUI::DefaultInit());
    sprite->AddQuadPrimitive(RAD_SYM("cursor_arrow"), 1);
    sprite->SetQuad(0, 0, cursorquad, texcoords, CImVector::kWhite);
    sprite->LinkToParent(CGlobal<CEngine>::Instance()->RootNode2D());
    sprite->SetT(C3Vector(-1000.0f, -1000.0f, -1000.0f));
    sprite->SetPriority(10000000);
    sprite->Hide();
    CQuad absoluteextents(0.0f);
    CQuad clientextents(0.0f);
    CSysWindow::AbsoluteWindowExtents(CGlobal<CEngine>::Instance()->DisplayHandle(), absoluteextents);
    CSysWindow::WindowExtents(CGlobal<CEngine>::Instance()->DisplayHandle(), clientextents);
    windowslack = (absoluteextents.h.x - clientextents.h.x - absoluteextents.l.x) / 2.0f;
    SInputCallbackInfo cbinfo(eMouse, 0, 0, 0.0f, this);
    CGlobal<CSysInputCallbackRegistry>::Instance()->AddCallback(&CGuiCursor::MouseUpdateCb, cbinfo);
}
}

namespace NRadEngine {
void CGuiCursor::Show() { sprite->Show(); }
void CGuiCursor::Hide() { sprite->Hide(); }
}

namespace NRadEngine {
void CGuiCursor::Update(unsigned __int64 elapsedus)
{
    CQuad window(0.0f);
    CSysWindow::AbsoluteWindowExtents(CGlobal<CEngine>::Instance()->displayhandle, window);
    if (xpos > window.h.x || xpos < window.l.x || ypos > window.h.y || ypos < window.l.y)
        return;
    justleftclicked = leftclicked && !leftclickedprev;
    leftclickedprev = leftclicked;
    elapsed = elapsedus;
    for (unsigned __int64 i = 0; i < updatecallbacks.Used(); ++i) {
        SGuiCursorUpdateEvent evtdata;
        evtdata.cursor = this;
        if (updatecallbacks[i].callback(evtdata))
            break;
    }
}
}

namespace NRadEngine {
unsigned int CGuiCursor::InClientArea() const
{
    CQuad window(0.0f);
    CSysWindow::WindowExtents(CGlobal<CEngine>::Instance()->displayhandle, window);
    if (clientx >= window.l.x && clientx <= window.h.x && clienty >= window.l.y && clienty <= window.h.y)
        return 1;
    return 0;
}
}

namespace NRadEngine {
void CGuiCursor::SetPosition(C2Vector newpos)
{
    xpos = newpos.x;
    ypos = newpos.y;
    CQuad window(0.0f);
    CSysWindow::AbsoluteWindowExtents(CGlobal<CEngine>::Instance()->displayhandle, window);
    clientx = xpos - window.l.x - windowslack;
    clienty = window.h.y - ypos - windowslack;
    sprite->SetT(C3Vector(clientx, clienty, 0.0f));
}
}

namespace NRadEngine {
void CGuiCursor::ProcessClick(unsigned __int64 clicktype)
{
    CQuad window(0.0f);
    CSysWindow::AbsoluteWindowExtents(CGlobal<CEngine>::Instance()->displayhandle, window);
    if (xpos > window.h.x || xpos < window.l.x || ypos > window.h.y || ypos < window.l.y)
        return;
    unsigned __int64 clickflag = 1;
    if (clicktype == 8)
        clickflag = 2;
    else if (clicktype == 7)
        clickflag = 4;
    for (unsigned __int64 i = 0; i < clickcallbacks.Used(); ++i) {
        SGuiCursorClickEvent evtdata;
        evtdata.x = clientx;
        evtdata.y = clienty;
        evtdata.flags = clickflag;
        if (clickcallbacks[i].callback(evtdata))
            break;
    }
}
}

namespace NRadEngine {
void CGuiCursor::ProcessRelease(unsigned __int64 releasetype)
{
    unsigned __int64 releaseflag = 1;
    if (releasetype == 8)
        releaseflag = 2;
    else if (releasetype == 7)
        releaseflag = 4;
    for (unsigned __int64 i = 0; i < releasecallbacks.Used(); ++i) {
        SGuiCursorReleaseEvent evtdata;
        evtdata.x = clientx;
        evtdata.y = clienty;
        evtdata.flags = releaseflag;
        if (releasecallbacks[i].callback(evtdata))
            break;
    }
}
}

namespace NRadEngine { namespace NRadGui { unsigned int CursorEnabled(); } }

namespace NRadEngine {

void CGuiCursor::MouseUpdateCb(const SInputCallbackInfo &info)
{
    CGuiCursor *cursor = static_cast<CGuiCursor *>(info.context);
    if (!cursor)
        return;

    if (info.inputsignal == 4 || info.inputsignal == 5)
    {
        C2Vector newpos(cursor->xpos, cursor->ypos);
        if (info.inputsignal == 4)
            newpos.x = info.signalval;
        else if (info.inputsignal == 5)
            newpos.y = info.signalval;
        cursor->SetPosition(newpos);
    }

    if (!NRadGui::CursorEnabled())
        return;

    if (info.inputsignal == 6)
    {
        if (CMath::FuzzyCmpEQ(info.signalval, 1.0f, 4.76837158e-07f))
        {
            cursor->leftclicked = 1;
            cursor->ProcessClick(info.inputsignal);
        }
        else if (cursor->leftclicked)
        {
            cursor->leftclicked = 0;
            cursor->ProcessRelease(info.inputsignal);
        }
    }
    else if (info.inputsignal == 8)
    {
        if (CMath::FuzzyCmpEQ(info.signalval, 1.0f, 4.76837158e-07f))
        {
            cursor->centerclicked = 1;
            cursor->ProcessClick(info.inputsignal);
        }
        else if (cursor->centerclicked)
        {
            cursor->centerclicked = 0;
            cursor->ProcessRelease(info.inputsignal);
        }
    }
    else if (info.inputsignal == 7)
    {
        if (CMath::FuzzyCmpEQ(info.signalval, 1.0f, 4.76837158e-07f))
        {
            cursor->rightclicked = 1;
            cursor->ProcessClick(info.inputsignal);
        }
        else if (cursor->rightclicked)
        {
            cursor->rightclicked = 0;
            cursor->ProcessRelease(info.inputsignal);
        }
    }
    else if (info.inputsignal == 9)
    {
        if (CMath::FuzzyCmpEQ(info.signalval, 1.0f, 4.76837158e-07f))
        {
            cursor->extra1clicked = 1;
            cursor->ProcessClick(info.inputsignal);
        }
        else if (cursor->extra1clicked)
        {
            cursor->extra1clicked = 0;
            cursor->ProcessRelease(info.inputsignal);
        }
    }
    else if (info.inputsignal == 10)
    {
        if (CMath::FuzzyCmpEQ(info.signalval, 1.0f, 4.76837158e-07f))
        {
            cursor->extra2clicked = 1;
            cursor->ProcessClick(info.inputsignal);
        }
        else if (cursor->extra2clicked)
        {
            cursor->extra2clicked = 0;
            cursor->ProcessRelease(info.inputsignal);
        }
    }
}

}
