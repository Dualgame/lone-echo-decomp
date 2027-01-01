#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14BatteryExpression {
public:
    struct SOutput {
    public:
        float power;
        float overchargepower;
        float maxpower;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    CR14BatteryExpression();
    void operator()(::NRadEngine::NRadGame::CR14BatteryExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryExpression) == 16, "sizeof NRadEngine::NRadGame::CR14BatteryExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14BatteryExpression::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryExpression, componentname) == 8, "offsetof NRadEngine::NRadGame::CR14BatteryExpression::componentname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14BatteryExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryExpression::SOutput, power) == 0, "offsetof NRadEngine::NRadGame::CR14BatteryExpression::SOutput::power");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryExpression::SOutput, overchargepower) == 4, "offsetof NRadEngine::NRadGame::CR14BatteryExpression::SOutput::overchargepower");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryExpression::SOutput, maxpower) == 8, "offsetof NRadEngine::NRadGame::CR14BatteryExpression::SOutput::maxpower");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14BatteryExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14BatteryExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(power);
    RAD_INSPECT(overchargepower);
    RAD_INSPECT(maxpower);
    return 0;
}
}}
