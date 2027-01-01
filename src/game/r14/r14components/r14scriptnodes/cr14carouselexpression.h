#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CR14CarouselExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    int increments;
    float startposition;
    float endposition;
    float offset;
    ::NRadEngine::SPad<4> pad_thai;
    void operator()(::NRadEngine::CR14CarouselExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CR14CarouselExpression) == 20, "sizeof NRadEngine::CR14CarouselExpression");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression, increments) == 0, "offsetof NRadEngine::CR14CarouselExpression::increments");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression, startposition) == 4, "offsetof NRadEngine::CR14CarouselExpression::startposition");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression, endposition) == 8, "offsetof NRadEngine::CR14CarouselExpression::endposition");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression, offset) == 12, "offsetof NRadEngine::CR14CarouselExpression::offset");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression, pad_thai) == 16, "offsetof NRadEngine::CR14CarouselExpression::pad_thai");
static_assert(sizeof(::NRadEngine::CR14CarouselExpression::SOutput) == 4, "sizeof NRadEngine::CR14CarouselExpression::SOutput");
static_assert(offsetof(::NRadEngine::CR14CarouselExpression::SOutput, output) == 0, "offsetof NRadEngine::CR14CarouselExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CR14CarouselExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(increments);
    RAD_INSPECT(startposition);
    RAD_INSPECT(endposition);
    RAD_INSPECT(offset);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CR14CarouselExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
