#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PowerSensorExpression {
public:
    struct SOutput {
    public:
        unsigned int creeppoweredcount;
        bool creepactorpowered;
        ::NRadEngine::SPad<3> outputpad_;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerSensorExpression) == 1, "sizeof NRadEngine::NRadGame::CR14PowerSensorExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput, creeppoweredcount) == 0, "offsetof NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput::creeppoweredcount");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput, creepactorpowered) == 4, "offsetof NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput::creepactorpowered");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput, outputpad_) == 5, "offsetof NRadEngine::NRadGame::CR14PowerSensorExpression::SOutput::outputpad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PowerSensorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PowerSensorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(creeppoweredcount);
    RAD_INSPECT(creepactorpowered);
    return 0;
}
}}
