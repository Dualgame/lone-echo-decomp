#pragma once

#include "engine/libs/game/data/snodegraph.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include <stddef.h>
namespace NRadEngine {
struct SRadSourceData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SNodeGraph nodegraph;
    ::NRadEngine::SShapeLists shapelists;
    void Detach();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SRadSourceData) == 1576, "sizeof NRadEngine::SRadSourceData");
static_assert(offsetof(::NRadEngine::SRadSourceData, nodegraph) == 0, "offsetof NRadEngine::SRadSourceData::nodegraph");
static_assert(offsetof(::NRadEngine::SRadSourceData, shapelists) == 656, "offsetof NRadEngine::SRadSourceData::shapelists");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SRadSourceData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(nodegraph);
    RAD_INSPECT(shapelists);
    return 0;
}
}
