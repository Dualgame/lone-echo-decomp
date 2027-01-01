#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PlayerHandVelocityExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int armselection = 0;
    bool worldspace = true;
    bool useaveraging = true;
    ::NRadEngine::SPad<2> pad_;
    void operator()(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression) == 8, "sizeof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression, armselection) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::armselection");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression, worldspace) == 4, "offsetof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::worldspace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression, useaveraging) == 5, "offsetof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::useaveraging");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression, pad_) == 6, "offsetof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerHandVelocityExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerHandVelocityExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(armselection);
    RAD_INSPECT(worldspace);
    RAD_INSPECT(useaveraging);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerHandVelocityExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
