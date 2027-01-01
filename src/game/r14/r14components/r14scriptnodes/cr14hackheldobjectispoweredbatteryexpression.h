#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HackHeldObjectIsPoweredBatteryExpression {
public:
    struct SOutput {
    public:
        bool ispoweredbattery;
        ::NRadEngine::SPad<7> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 batterytag;
    void operator()(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression) == 16, "sizeof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression, batterytag) == 8, "offsetof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::batterytag");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput, ispoweredbattery) == 0, "offsetof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput::ispoweredbattery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14HackHeldObjectIsPoweredBatteryExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HackHeldObjectIsPoweredBatteryExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(batterytag);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HackHeldObjectIsPoweredBatteryExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(ispoweredbattery);
    return 0;
}
}}
