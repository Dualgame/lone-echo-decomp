#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CGuiCursor; }
struct NRadEngine_CGuiCursor_SGuiCursorCb_NRadEngine_CCallback_NRadEngine_SGuiCursorClickEvent_const_unsigned_int;
struct NRadEngine_CGuiCursor_SGuiCursorCb_NRadEngine_CCallback_NRadEngine_SGuiCursorReleaseEvent_const_unsigned_int;
struct NRadEngine_CGuiCursor_SGuiCursorCb_NRadEngine_CCallback_NRadEngine_SGuiCursorUpdateEvent_const_unsigned_int;
namespace NRadEngine { class CSpriteUI; }
namespace NRadEngine { template <class T0, class T1> class CCallback; }
namespace NRadEngine { struct SGuiCursorClickEvent; }
namespace NRadEngine { struct SGuiCursorReleaseEvent; }
namespace NRadEngine { struct SGuiCursorUpdateEvent; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct SInputCallbackInfo; }
namespace NRadEngine {
struct SGuiCursorClickEvent {
public:
    float x;
    float y;
    unsigned __int64 flags;
};
}
static_assert(sizeof(::NRadEngine::SGuiCursorClickEvent) == 16, "sizeof NRadEngine::SGuiCursorClickEvent");
static_assert(offsetof(::NRadEngine::SGuiCursorClickEvent, x) == 0, "offsetof NRadEngine::SGuiCursorClickEvent::x");
static_assert(offsetof(::NRadEngine::SGuiCursorClickEvent, y) == 4, "offsetof NRadEngine::SGuiCursorClickEvent::y");
static_assert(offsetof(::NRadEngine::SGuiCursorClickEvent, flags) == 8, "offsetof NRadEngine::SGuiCursorClickEvent::flags");
namespace NRadEngine {
struct SGuiCursorReleaseEvent {
public:
    float x;
    float y;
    unsigned __int64 flags;
};
}
static_assert(sizeof(::NRadEngine::SGuiCursorReleaseEvent) == 16, "sizeof NRadEngine::SGuiCursorReleaseEvent");
static_assert(offsetof(::NRadEngine::SGuiCursorReleaseEvent, x) == 0, "offsetof NRadEngine::SGuiCursorReleaseEvent::x");
static_assert(offsetof(::NRadEngine::SGuiCursorReleaseEvent, y) == 4, "offsetof NRadEngine::SGuiCursorReleaseEvent::y");
static_assert(offsetof(::NRadEngine::SGuiCursorReleaseEvent, flags) == 8, "offsetof NRadEngine::SGuiCursorReleaseEvent::flags");
namespace NRadEngine {
struct SGuiCursorUpdateEvent {
public:
    ::NRadEngine::CGuiCursor * cursor;
};
}
static_assert(sizeof(::NRadEngine::SGuiCursorUpdateEvent) == 8, "sizeof NRadEngine::SGuiCursorUpdateEvent");
static_assert(offsetof(::NRadEngine::SGuiCursorUpdateEvent, cursor) == 0, "offsetof NRadEngine::SGuiCursorUpdateEvent::cursor");
namespace NRadEngine {
class CGuiCursor {
public:
    template <class T0> struct SGuiCursorCb {
        __int64 priority;
        T0 callback;
    };
    ::NRadEngine::CTable<SGuiCursorCb<::NRadEngine::CCallback<::NRadEngine::SGuiCursorClickEvent const &,unsigned int>>> clickcallbacks;
    ::NRadEngine::CTable<SGuiCursorCb<::NRadEngine::CCallback<::NRadEngine::SGuiCursorReleaseEvent const &,unsigned int>>> releasecallbacks;
    ::NRadEngine::CTable<SGuiCursorCb<::NRadEngine::CCallback<::NRadEngine::SGuiCursorUpdateEvent const &,unsigned int>>> updatecallbacks;
    ::NRadEngine::CSpriteUI * sprite;
    unsigned __int64 elapsed;
    float xpos;
    float ypos;
    float clientx;
    float clienty;
    float windowslack;
    unsigned int leftclicked;
    unsigned int centerclicked;
    unsigned int rightclicked;
    unsigned int extra1clicked;
    unsigned int extra2clicked;
    unsigned int leftclickedprev;
    unsigned int justleftclicked;
    CGuiCursor();
    void Show();
    void Hide();
    void Update(unsigned __int64);
    unsigned __int64 Elapsed() const;
    void AddClickCallback(const ::NRadEngine::CCallback<::NRadEngine::SGuiCursorClickEvent const &,unsigned int> &, __int64);
    void AddReleaseCallback(const ::NRadEngine::CCallback<::NRadEngine::SGuiCursorReleaseEvent const &,unsigned int> &, __int64);
    void AddUpdateCallback(const ::NRadEngine::CCallback<::NRadEngine::SGuiCursorUpdateEvent const &,unsigned int> &, __int64);
    void RemoveClickCallback(void *);
    void RemoveReleaseCallback(void *);
    void RemoveUpdateCallback(void *);
    unsigned int InClientArea() const;
    ::NRadEngine::C2Vector Position() const;
    ::NRadEngine::C2Vector ClientPosition() const;
    const ::NRadEngine::CSpriteUI * CursorSprite() const;
    unsigned int LeftClicked() const;
    unsigned int CenterClicked() const;
    unsigned int RightClicked() const;
    unsigned int Extra1Clicked() const;
    unsigned int Extra2Clicked() const;
    void SetPosition(::NRadEngine::C2Vector);
    void ProcessClick(unsigned __int64);
    void ProcessRelease(unsigned __int64);
    unsigned int LeftJustClicked() const;
    static void MouseUpdateCb(const ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CGuiCursor) == 232, "sizeof NRadEngine::CGuiCursor");
static_assert(offsetof(::NRadEngine::CGuiCursor, clickcallbacks) == 0, "offsetof NRadEngine::CGuiCursor::clickcallbacks");
static_assert(offsetof(::NRadEngine::CGuiCursor, releasecallbacks) == 56, "offsetof NRadEngine::CGuiCursor::releasecallbacks");
static_assert(offsetof(::NRadEngine::CGuiCursor, updatecallbacks) == 112, "offsetof NRadEngine::CGuiCursor::updatecallbacks");
static_assert(offsetof(::NRadEngine::CGuiCursor, sprite) == 168, "offsetof NRadEngine::CGuiCursor::sprite");
static_assert(offsetof(::NRadEngine::CGuiCursor, elapsed) == 176, "offsetof NRadEngine::CGuiCursor::elapsed");
static_assert(offsetof(::NRadEngine::CGuiCursor, xpos) == 184, "offsetof NRadEngine::CGuiCursor::xpos");
static_assert(offsetof(::NRadEngine::CGuiCursor, ypos) == 188, "offsetof NRadEngine::CGuiCursor::ypos");
static_assert(offsetof(::NRadEngine::CGuiCursor, clientx) == 192, "offsetof NRadEngine::CGuiCursor::clientx");
static_assert(offsetof(::NRadEngine::CGuiCursor, clienty) == 196, "offsetof NRadEngine::CGuiCursor::clienty");
static_assert(offsetof(::NRadEngine::CGuiCursor, windowslack) == 200, "offsetof NRadEngine::CGuiCursor::windowslack");
static_assert(offsetof(::NRadEngine::CGuiCursor, leftclicked) == 204, "offsetof NRadEngine::CGuiCursor::leftclicked");
static_assert(offsetof(::NRadEngine::CGuiCursor, centerclicked) == 208, "offsetof NRadEngine::CGuiCursor::centerclicked");
static_assert(offsetof(::NRadEngine::CGuiCursor, rightclicked) == 212, "offsetof NRadEngine::CGuiCursor::rightclicked");
static_assert(offsetof(::NRadEngine::CGuiCursor, extra1clicked) == 216, "offsetof NRadEngine::CGuiCursor::extra1clicked");
static_assert(offsetof(::NRadEngine::CGuiCursor, extra2clicked) == 220, "offsetof NRadEngine::CGuiCursor::extra2clicked");
static_assert(offsetof(::NRadEngine::CGuiCursor, leftclickedprev) == 224, "offsetof NRadEngine::CGuiCursor::leftclickedprev");
static_assert(offsetof(::NRadEngine::CGuiCursor, justleftclicked) == 228, "offsetof NRadEngine::CGuiCursor::justleftclicked");

#include "engine/libs/numerics/c2vector.h"
namespace NRadEngine {
inline C2Vector CGuiCursor::ClientPosition() const { return C2Vector(clientx, clienty); }
inline unsigned int CGuiCursor::LeftClicked() const { return leftclicked; }
inline unsigned int CGuiCursor::RightClicked() const { return rightclicked; }
inline unsigned int CGuiCursor::CenterClicked() const { return centerclicked; }
inline unsigned int CGuiCursor::Extra1Clicked() const { return extra1clicked; }
inline unsigned int CGuiCursor::Extra2Clicked() const { return extra2clicked; }
}

#include "engine/libs/containers/ccallback.h"
