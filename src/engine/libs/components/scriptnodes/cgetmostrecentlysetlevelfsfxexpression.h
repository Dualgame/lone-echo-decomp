#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CGetMostRecentlySetLevelFSFXExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector tint = ::NRadEngine::C3Vector::zero;
        float saturation = 0.0f;
        float bloom = 0.0f;
        float exposure = 0.0f;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression) == 1, "sizeof NRadEngine::CGetMostRecentlySetLevelFSFXExpression");
static_assert(sizeof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput) == 24, "sizeof NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput");
static_assert(offsetof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput, tint) == 0, "offsetof NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput::tint");
static_assert(offsetof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput, saturation) == 12, "offsetof NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput::saturation");
static_assert(offsetof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput, bloom) == 16, "offsetof NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput::bloom");
static_assert(offsetof(::NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput, exposure) == 20, "offsetof NRadEngine::CGetMostRecentlySetLevelFSFXExpression::SOutput::exposure");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CGetMostRecentlySetLevelFSFXExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CGetMostRecentlySetLevelFSFXExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(tint);
    RAD_INSPECT(saturation);
    RAD_INSPECT(bloom);
    RAD_INSPECT(exposure);
    return 0;
}
}
