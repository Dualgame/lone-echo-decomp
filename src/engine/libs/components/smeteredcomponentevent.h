#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/script/cscriptinstance.h"
#include <stddef.h>
namespace NRadEngine {
struct SMeteredComponentEvent : public ::NRadEngine::SComponentEvent {
    static const unsigned __int64 kDataVersion;
    float timeout = 0.0f;
    ::NRadEngine::SPad<4> paddleball_;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SComponentEvent::Inspect(inspector));
        RAD_INSPECT(timeout);
        RAD_INSPECT(paddleball_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SMeteredComponentEvent) == 64, "sizeof NRadEngine::SMeteredComponentEvent");
static_assert(offsetof(::NRadEngine::SMeteredComponentEvent, timeout) == 56, "offsetof NRadEngine::SMeteredComponentEvent::timeout");
static_assert(offsetof(::NRadEngine::SMeteredComponentEvent, paddleball_) == 60, "offsetof NRadEngine::SMeteredComponentEvent::paddleball_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
