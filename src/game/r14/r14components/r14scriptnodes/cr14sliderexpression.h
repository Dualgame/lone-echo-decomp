#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SliderExpression {
public:
    struct SOutput {
    public:
        bool leftfingerintersecting;
        bool rightfingerintersecting;
        bool fingerintersecting;
        bool pad;
        float percentagealongpath;
        unsigned __int64 tickamountalongpath;
        unsigned __int64 tickcount;
        float speed;
        ::NRadEngine::C3Vector sliderposition;
        ::NRadEngine::C3Vector closestfingerposition;
        float closestfingerdistance;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    void operator()(::NRadEngine::NRadGame::CR14SliderExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderExpression) == 8, "sizeof NRadEngine::NRadGame::CR14SliderExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14SliderExpression::actorname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput) == 56, "sizeof NRadEngine::NRadGame::CR14SliderExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, leftfingerintersecting) == 0, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::leftfingerintersecting");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, rightfingerintersecting) == 1, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::rightfingerintersecting");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, fingerintersecting) == 2, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::fingerintersecting");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, pad) == 3, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, percentagealongpath) == 4, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::percentagealongpath");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, tickamountalongpath) == 8, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::tickamountalongpath");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, tickcount) == 16, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::tickcount");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, speed) == 24, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::speed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, sliderposition) == 28, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::sliderposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, closestfingerposition) == 40, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::closestfingerposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderExpression::SOutput, closestfingerdistance) == 52, "offsetof NRadEngine::NRadGame::CR14SliderExpression::SOutput::closestfingerdistance");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SliderExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SliderExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(leftfingerintersecting);
    RAD_INSPECT(rightfingerintersecting);
    RAD_INSPECT(fingerintersecting);
    RAD_INSPECT(percentagealongpath);
    RAD_INSPECT(tickamountalongpath);
    RAD_INSPECT(tickcount);
    RAD_INSPECT(speed);
    RAD_INSPECT(sliderposition);
    RAD_INSPECT(closestfingerposition);
    RAD_INSPECT(closestfingerdistance);
    return 0;
}
}}
