#pragma once

#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CFirstEnabledComponentExpression {
public:
    struct SOutput {
    public:
        bool valid = false;
        ::NRadEngine::SPad<7> pad;
        ::NRadEngine::CSymbol64 componentname = ::NRadEngine::kEmptySymbol;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 type;
    void operator()(::NRadEngine::CFirstEnabledComponentExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CFirstEnabledComponentExpression) == 16, "sizeof NRadEngine::CFirstEnabledComponentExpression");
static_assert(offsetof(::NRadEngine::CFirstEnabledComponentExpression, actor) == 0, "offsetof NRadEngine::CFirstEnabledComponentExpression::actor");
static_assert(offsetof(::NRadEngine::CFirstEnabledComponentExpression, type) == 8, "offsetof NRadEngine::CFirstEnabledComponentExpression::type");
static_assert(sizeof(::NRadEngine::CFirstEnabledComponentExpression::SOutput) == 16, "sizeof NRadEngine::CFirstEnabledComponentExpression::SOutput");
static_assert(offsetof(::NRadEngine::CFirstEnabledComponentExpression::SOutput, valid) == 0, "offsetof NRadEngine::CFirstEnabledComponentExpression::SOutput::valid");
static_assert(offsetof(::NRadEngine::CFirstEnabledComponentExpression::SOutput, pad) == 1, "offsetof NRadEngine::CFirstEnabledComponentExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::CFirstEnabledComponentExpression::SOutput, componentname) == 8, "offsetof NRadEngine::CFirstEnabledComponentExpression::SOutput::componentname");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CFirstEnabledComponentExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(type);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CFirstEnabledComponentExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(valid);
    RAD_INSPECT(componentname);
    return 0;
}
}
