#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActorInVolumeExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 volume;
    void operator()(::NRadEngine::CActorInVolumeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActorInVolumeExpression) == 16, "sizeof NRadEngine::CActorInVolumeExpression");
static_assert(offsetof(::NRadEngine::CActorInVolumeExpression, actor) == 0, "offsetof NRadEngine::CActorInVolumeExpression::actor");
static_assert(offsetof(::NRadEngine::CActorInVolumeExpression, volume) == 8, "offsetof NRadEngine::CActorInVolumeExpression::volume");
static_assert(sizeof(::NRadEngine::CActorInVolumeExpression::SOutput) == 4, "sizeof NRadEngine::CActorInVolumeExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActorInVolumeExpression::SOutput, output) == 0, "offsetof NRadEngine::CActorInVolumeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActorInVolumeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(volume);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CActorInVolumeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
