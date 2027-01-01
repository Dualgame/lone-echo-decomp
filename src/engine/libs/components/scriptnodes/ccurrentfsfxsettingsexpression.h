#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCurrentFSFXSettingsExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector tint = ::NRadEngine::C3Vector::zero;
        float saturation = 0.0f;
        float bloom = 0.0f;
        float exposure = 0.0f;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCurrentFSFXSettingsExpression) == 1, "sizeof NRadEngine::CCurrentFSFXSettingsExpression");
static_assert(sizeof(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput) == 24, "sizeof NRadEngine::CCurrentFSFXSettingsExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput, tint) == 0, "offsetof NRadEngine::CCurrentFSFXSettingsExpression::SOutput::tint");
static_assert(offsetof(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput, saturation) == 12, "offsetof NRadEngine::CCurrentFSFXSettingsExpression::SOutput::saturation");
static_assert(offsetof(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput, bloom) == 16, "offsetof NRadEngine::CCurrentFSFXSettingsExpression::SOutput::bloom");
static_assert(offsetof(::NRadEngine::CCurrentFSFXSettingsExpression::SOutput, exposure) == 20, "offsetof NRadEngine::CCurrentFSFXSettingsExpression::SOutput::exposure");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCurrentFSFXSettingsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CCurrentFSFXSettingsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(tint);
    RAD_INSPECT(saturation);
    RAD_INSPECT(bloom);
    RAD_INSPECT(exposure);
    return 0;
}
}
