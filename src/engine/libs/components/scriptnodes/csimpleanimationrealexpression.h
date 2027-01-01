#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSimpleAnimationRealExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 nodename;
    ::NRadEngine::CSymbol64 attributename;
    void operator()(::NRadEngine::CSimpleAnimationRealExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSimpleAnimationRealExpression) == 32, "sizeof NRadEngine::CSimpleAnimationRealExpression");
static_assert(offsetof(::NRadEngine::CSimpleAnimationRealExpression, actor) == 0, "offsetof NRadEngine::CSimpleAnimationRealExpression::actor");
static_assert(offsetof(::NRadEngine::CSimpleAnimationRealExpression, component) == 8, "offsetof NRadEngine::CSimpleAnimationRealExpression::component");
static_assert(offsetof(::NRadEngine::CSimpleAnimationRealExpression, nodename) == 16, "offsetof NRadEngine::CSimpleAnimationRealExpression::nodename");
static_assert(offsetof(::NRadEngine::CSimpleAnimationRealExpression, attributename) == 24, "offsetof NRadEngine::CSimpleAnimationRealExpression::attributename");
static_assert(sizeof(::NRadEngine::CSimpleAnimationRealExpression::SOutput) == 4, "sizeof NRadEngine::CSimpleAnimationRealExpression::SOutput");
static_assert(offsetof(::NRadEngine::CSimpleAnimationRealExpression::SOutput, output) == 0, "offsetof NRadEngine::CSimpleAnimationRealExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSimpleAnimationRealExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(nodename);
    RAD_INSPECT(attributename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSimpleAnimationRealExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
