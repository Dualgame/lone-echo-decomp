#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CBuildRotationExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CQuaternion rotation;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector up;
    ::NRadEngine::C3Vector forward;
    CBuildRotationExpression();
    void operator()(::NRadEngine::CBuildRotationExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CBuildRotationExpression) == 24, "sizeof NRadEngine::CBuildRotationExpression");
static_assert(offsetof(::NRadEngine::CBuildRotationExpression, up) == 0, "offsetof NRadEngine::CBuildRotationExpression::up");
static_assert(offsetof(::NRadEngine::CBuildRotationExpression, forward) == 12, "offsetof NRadEngine::CBuildRotationExpression::forward");
static_assert(sizeof(::NRadEngine::CBuildRotationExpression::SOutput) == 16, "sizeof NRadEngine::CBuildRotationExpression::SOutput");
static_assert(offsetof(::NRadEngine::CBuildRotationExpression::SOutput, rotation) == 0, "offsetof NRadEngine::CBuildRotationExpression::SOutput::rotation");
namespace NRadEngine {
inline CBuildRotationExpression::CBuildRotationExpression() {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CBuildRotationExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(up);
    RAD_INSPECT(forward);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CBuildRotationExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(rotation);
    return 0;
}
}
