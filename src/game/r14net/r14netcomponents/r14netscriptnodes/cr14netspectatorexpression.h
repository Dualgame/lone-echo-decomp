#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetSpectatorExpression {
public:
    struct SOutput {
    public:
        unsigned short selectedteamid;
        unsigned short selectedteamslot;
        unsigned int uistate;
        bool povcam;
        bool followcammode;
        bool levelcam;
        ::NRadEngine::SPad<1> pad;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetSpectatorExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, selectedteamid) == 0, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::selectedteamid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, selectedteamslot) == 2, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::selectedteamslot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, uistate) == 4, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::uistate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, povcam) == 8, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::povcam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, followcammode) == 9, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::followcammode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, levelcam) == 10, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::levelcam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput, pad) == 11, "offsetof NRadEngine::NRadGame::CR14NetSpectatorExpression::SOutput::pad");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSpectatorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(selectedteamid);
    RAD_INSPECT(selectedteamslot);
    RAD_INSPECT(uistate);
    RAD_INSPECT(povcam);
    RAD_INSPECT(followcammode);
    RAD_INSPECT(levelcam);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSpectatorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
