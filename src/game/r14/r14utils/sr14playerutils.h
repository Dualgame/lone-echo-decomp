#pragma once
#include "game/cgamesavestream.h"

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerEvents {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 killplayer;
    ::NRadEngine::CSymbol64 playerreviving;
    ::NRadEngine::CSymbol64 touchedinactivecyst;
    ::NRadEngine::CSymbol64 touchedinactivecreep;
    ::NRadEngine::CSymbol64 touchedactivecyst;
    ::NRadEngine::CSymbol64 touchedactivecreep;
    ::NRadEngine::CSymbol64 cannotboost;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(killplayer);
        RAD_INSPECT(playerreviving);
        RAD_INSPECT(touchedinactivecyst);
        RAD_INSPECT(touchedinactivecreep);
        RAD_INSPECT(touchedactivecyst);
        RAD_INSPECT(touchedactivecreep);
        RAD_INSPECT(cannotboost);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerEvents) == 56, "sizeof NRadEngine::NRadGame::SR14PlayerEvents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, killplayer) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::killplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, playerreviving) == 8, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::playerreviving");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, touchedinactivecyst) == 16, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::touchedinactivecyst");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, touchedinactivecreep) == 24, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::touchedinactivecreep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, touchedactivecyst) == 32, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::touchedactivecyst");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, touchedactivecreep) == 40, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::touchedactivecreep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerEvents, cannotboost) == 48, "offsetof NRadEngine::NRadGame::SR14PlayerEvents::cannotboost");
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerSounds {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSoundSymbol rotationspeed;
    ::NRadEngine::CSoundSymbol playerspeed;
    ::NRadEngine::CSoundSymbol boost;
    ::NRadEngine::CSoundSymbol brake;
    ::NRadEngine::CSoundSymbol thrusterinput;
    ::NRadEngine::CSoundSymbol thrusterdirection;
    ::NRadEngine::CSoundSymbol breathingloop;
    ::NRadEngine::CSoundSymbol collision;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerSounds) == 32, "sizeof NRadEngine::NRadGame::SR14PlayerSounds");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, rotationspeed) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::rotationspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, playerspeed) == 4, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::playerspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, boost) == 8, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::boost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, brake) == 12, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::brake");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, thrusterinput) == 16, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::thrusterinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, thrusterdirection) == 20, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::thrusterdirection");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, breathingloop) == 24, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::breathingloop");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerSounds, collision) == 28, "offsetof NRadEngine::NRadGame::SR14PlayerSounds::collision");

namespace NRadEngine {
template <class T0>
int NRadEngine::NRadGame::SR14PlayerSounds::Inspect(T0 &inspector)
{
    inspector.stream.Copy(rotationspeed);
    inspector.stream.Copy(playerspeed);
    inspector.stream.Copy(boost);
    inspector.stream.Copy(brake);
    inspector.stream.Copy(thrusterinput);
    inspector.stream.Copy(thrusterdirection);
    inspector.stream.Copy(breathingloop);
    inspector.stream.Copy(collision);
    return 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
template <> inline int NRadGame::SR14PlayerSounds::Inspect(CBinaryStreamInspectorAttach::CPointerFixupInspector &inspector) {
    typedef CBinaryStreamInspectorAttach::CPointerFixupInspector I;
    RAD_INSPECT(rotationspeed);
    RAD_INSPECT(playerspeed);
    RAD_INSPECT(boost);
    RAD_INSPECT(brake);
    RAD_INSPECT(thrusterinput);
    RAD_INSPECT(thrusterdirection);
    RAD_INSPECT(breathingloop);
    RAD_INSPECT(collision);
    return 0;
}
}
