#pragma once

#include "engine/libs/gs/data/cgreflectionprobemetadata.h"
#include <stddef.h>
namespace NRadEngine {
class CGReflectionProbeData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SReflectionProbeMetaData metadata;
    unsigned int HasData() const;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(metadata);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CGReflectionProbeData) == 344, "sizeof NRadEngine::CGReflectionProbeData");
static_assert(offsetof(::NRadEngine::CGReflectionProbeData, metadata) == 0, "offsetof NRadEngine::CGReflectionProbeData::metadata");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
