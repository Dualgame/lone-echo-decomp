#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDistanceExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 sourcemodel;
    ::NRadEngine::CSymbol64 sourcejointorrefpoint;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    ::NRadEngine::CSymbol64 targetmodel;
    ::NRadEngine::CSymbol64 targetjointorrefpoint;
    int sourcetype = 0;
    int targettype = 0;
    void operator()(::NRadEngine::CDistanceExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(sourcemodel);
        RAD_INSPECT(sourcejointorrefpoint);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targetcomponent);
        RAD_INSPECT(targetmodel);
        RAD_INSPECT(targetjointorrefpoint);
        RAD_INSPECT(sourcetype);
        RAD_INSPECT(targettype);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CDistanceExpression) == 72, "sizeof NRadEngine::CDistanceExpression");
static_assert(offsetof(::NRadEngine::CDistanceExpression, actor) == 0, "offsetof NRadEngine::CDistanceExpression::actor");
static_assert(offsetof(::NRadEngine::CDistanceExpression, component) == 8, "offsetof NRadEngine::CDistanceExpression::component");
static_assert(offsetof(::NRadEngine::CDistanceExpression, sourcemodel) == 16, "offsetof NRadEngine::CDistanceExpression::sourcemodel");
static_assert(offsetof(::NRadEngine::CDistanceExpression, sourcejointorrefpoint) == 24, "offsetof NRadEngine::CDistanceExpression::sourcejointorrefpoint");
static_assert(offsetof(::NRadEngine::CDistanceExpression, targetactor) == 32, "offsetof NRadEngine::CDistanceExpression::targetactor");
static_assert(offsetof(::NRadEngine::CDistanceExpression, targetcomponent) == 40, "offsetof NRadEngine::CDistanceExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CDistanceExpression, targetmodel) == 48, "offsetof NRadEngine::CDistanceExpression::targetmodel");
static_assert(offsetof(::NRadEngine::CDistanceExpression, targetjointorrefpoint) == 56, "offsetof NRadEngine::CDistanceExpression::targetjointorrefpoint");
static_assert(offsetof(::NRadEngine::CDistanceExpression, sourcetype) == 64, "offsetof NRadEngine::CDistanceExpression::sourcetype");
static_assert(offsetof(::NRadEngine::CDistanceExpression, targettype) == 68, "offsetof NRadEngine::CDistanceExpression::targettype");
static_assert(sizeof(::NRadEngine::CDistanceExpression::SOutput) == 4, "sizeof NRadEngine::CDistanceExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDistanceExpression::SOutput, output) == 0, "offsetof NRadEngine::CDistanceExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
template <class I> int CDistanceExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
