#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cfiber.h"
#include <stddef.h>
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CGameSpaceShutdownFiber : public ::NRadEngine::CFiber {
public:
    ::NRadEngine::CncaGameSpace * gamespace;
    ::NRadEngine::CSymbol64 levelname;
    float timeslice;
    ::NRadEngine::SPad<4> pad_;
    void (* callback)(void *, ::NRadEngine::CSymbol64);
    void *callbackcontext;
    virtual void Run();
    CGameSpaceShutdownFiber();
};
}
static_assert(sizeof(::NRadEngine::CGameSpaceShutdownFiber) == 112, "sizeof NRadEngine::CGameSpaceShutdownFiber");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, gamespace) == 72, "offsetof NRadEngine::CGameSpaceShutdownFiber::gamespace");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, levelname) == 80, "offsetof NRadEngine::CGameSpaceShutdownFiber::levelname");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, timeslice) == 88, "offsetof NRadEngine::CGameSpaceShutdownFiber::timeslice");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, pad_) == 92, "offsetof NRadEngine::CGameSpaceShutdownFiber::pad_");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, callback) == 96, "offsetof NRadEngine::CGameSpaceShutdownFiber::callback");
static_assert(offsetof(::NRadEngine::CGameSpaceShutdownFiber, callbackcontext) == 104, "offsetof NRadEngine::CGameSpaceShutdownFiber::callbackcontext");
