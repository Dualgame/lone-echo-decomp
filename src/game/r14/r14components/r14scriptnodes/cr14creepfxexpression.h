#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14CreepFXExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector worldpos;
        bool valid;
        ::NRadEngine::SPad<3> outputpad_;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int appendage = 0;
    unsigned int index = 0;
    float distance = 3.402823466e+38f;
    ::NRadEngine::SPad<4> inputpad_;
    void operator()(::NRadEngine::NRadGame::CR14CreepFXExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepFXExpression) == 16, "sizeof NRadEngine::NRadGame::CR14CreepFXExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression, appendage) == 0, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::appendage");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression, index) == 4, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression, distance) == 8, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::distance");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression, inputpad_) == 12, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::inputpad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepFXExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14CreepFXExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression::SOutput, worldpos) == 0, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::SOutput::worldpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression::SOutput, valid) == 12, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::SOutput::valid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepFXExpression::SOutput, outputpad_) == 13, "offsetof NRadEngine::NRadGame::CR14CreepFXExpression::SOutput::outputpad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CreepFXExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(appendage);
    RAD_INSPECT(index);
    RAD_INSPECT(distance);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CreepFXExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(worldpos);
    RAD_INSPECT(valid);
    return 0;
}
}}
