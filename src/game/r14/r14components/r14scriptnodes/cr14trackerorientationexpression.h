#pragma once

#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TrackerOrientationExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CQuaternion output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index;
    CR14TrackerOrientationExpression();
    void operator()(::NRadEngine::NRadGame::CR14TrackerOrientationExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerOrientationExpression) == 4, "sizeof NRadEngine::NRadGame::CR14TrackerOrientationExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerOrientationExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerOrientationExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerOrientationExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14TrackerOrientationExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerOrientationExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerOrientationExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14TrackerOrientationExpression::CR14TrackerOrientationExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerOrientationExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerOrientationExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
