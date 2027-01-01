#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14CameraLookingAtShapeExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 modelname;
    ::NRadEngine::CSymbol64 shapename;
    CR14CameraLookingAtShapeExpression();
    void operator()(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression) == 24, "sizeof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression, modelname) == 8, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::modelname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression, shapename) == 16, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::shapename");
static_assert(sizeof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CameraLookingAtShapeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(modelname);
    RAD_INSPECT(shapename);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CameraLookingAtShapeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
