#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CInputExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 inputdevice;
    unsigned __int64 deviceidx;
    ::NRadEngine::CSymbol64 inputname;
    CInputExpression();
    void operator()(::NRadEngine::CInputExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CInputExpression) == 40, "sizeof NRadEngine::CInputExpression");
static_assert(offsetof(::NRadEngine::CInputExpression, actor) == 0, "offsetof NRadEngine::CInputExpression::actor");
static_assert(offsetof(::NRadEngine::CInputExpression, component) == 8, "offsetof NRadEngine::CInputExpression::component");
static_assert(offsetof(::NRadEngine::CInputExpression, inputdevice) == 16, "offsetof NRadEngine::CInputExpression::inputdevice");
static_assert(offsetof(::NRadEngine::CInputExpression, deviceidx) == 24, "offsetof NRadEngine::CInputExpression::deviceidx");
static_assert(offsetof(::NRadEngine::CInputExpression, inputname) == 32, "offsetof NRadEngine::CInputExpression::inputname");
static_assert(sizeof(::NRadEngine::CInputExpression::SOutput) == 4, "sizeof NRadEngine::CInputExpression::SOutput");
static_assert(offsetof(::NRadEngine::CInputExpression::SOutput, output) == 0, "offsetof NRadEngine::CInputExpression::SOutput::output");
namespace NRadEngine {
inline CInputExpression::CInputExpression() : deviceidx(-1) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CInputExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(inputdevice);
    RAD_INSPECT(deviceidx);
    RAD_INSPECT(inputname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CInputExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
