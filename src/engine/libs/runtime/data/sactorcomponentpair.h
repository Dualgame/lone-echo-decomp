#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine {
struct SActorComponentPair {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection actor;
    ::NRadEngine::CSymbol64 component;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SActorComponentPair) == 24, "sizeof NRadEngine::SActorComponentPair");
static_assert(offsetof(::NRadEngine::SActorComponentPair, actor) == 0, "offsetof NRadEngine::SActorComponentPair::actor");
static_assert(offsetof(::NRadEngine::SActorComponentPair, component) == 16, "offsetof NRadEngine::SActorComponentPair::component");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
