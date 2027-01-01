#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSoundRtpcExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSoundSymbol rtpcid;
    float defval;
    CSoundRtpcExpression();
    void operator()(::NRadEngine::CSoundRtpcExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSoundRtpcExpression) == 24, "sizeof NRadEngine::CSoundRtpcExpression");
static_assert(offsetof(::NRadEngine::CSoundRtpcExpression, actor) == 0, "offsetof NRadEngine::CSoundRtpcExpression::actor");
static_assert(offsetof(::NRadEngine::CSoundRtpcExpression, component) == 8, "offsetof NRadEngine::CSoundRtpcExpression::component");
static_assert(offsetof(::NRadEngine::CSoundRtpcExpression, rtpcid) == 16, "offsetof NRadEngine::CSoundRtpcExpression::rtpcid");
static_assert(offsetof(::NRadEngine::CSoundRtpcExpression, defval) == 20, "offsetof NRadEngine::CSoundRtpcExpression::defval");
static_assert(sizeof(::NRadEngine::CSoundRtpcExpression::SOutput) == 4, "sizeof NRadEngine::CSoundRtpcExpression::SOutput");
static_assert(offsetof(::NRadEngine::CSoundRtpcExpression::SOutput, output) == 0, "offsetof NRadEngine::CSoundRtpcExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSoundRtpcExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(rtpcid);
    RAD_INSPECT(defval);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSoundRtpcExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
