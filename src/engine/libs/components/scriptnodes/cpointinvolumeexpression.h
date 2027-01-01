#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CPointInVolumeExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 volume;
    ::NRadEngine::C3Vector point;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::CPointInVolumeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPointInVolumeExpression) == 24, "sizeof NRadEngine::CPointInVolumeExpression");
static_assert(offsetof(::NRadEngine::CPointInVolumeExpression, volume) == 0, "offsetof NRadEngine::CPointInVolumeExpression::volume");
static_assert(offsetof(::NRadEngine::CPointInVolumeExpression, point) == 8, "offsetof NRadEngine::CPointInVolumeExpression::point");
static_assert(offsetof(::NRadEngine::CPointInVolumeExpression, pad_) == 20, "offsetof NRadEngine::CPointInVolumeExpression::pad_");
static_assert(sizeof(::NRadEngine::CPointInVolumeExpression::SOutput) == 1, "sizeof NRadEngine::CPointInVolumeExpression::SOutput");
static_assert(offsetof(::NRadEngine::CPointInVolumeExpression::SOutput, output) == 0, "offsetof NRadEngine::CPointInVolumeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CPointInVolumeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(point);
    RAD_INSPECT(volume);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CPointInVolumeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
