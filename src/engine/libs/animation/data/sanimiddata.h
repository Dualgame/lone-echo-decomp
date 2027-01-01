#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { struct SAnimIdData; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine {
struct SAnimIdData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CAssetName animset;
    unsigned int operator==(const ::NRadEngine::SAnimIdData &) const;
    unsigned int operator!=(const ::NRadEngine::SAnimIdData &) const;
    unsigned int Valid() const;
    void FillSpec(::NRadEngine::SPlayAnimSpec &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SAnimIdData) == 16, "sizeof NRadEngine::SAnimIdData");
static_assert(offsetof(::NRadEngine::SAnimIdData, name) == 0, "offsetof NRadEngine::SAnimIdData::name");
static_assert(offsetof(::NRadEngine::SAnimIdData, animset) == 8, "offsetof NRadEngine::SAnimIdData::animset");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAnimIdData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(animset);
    return 0;
}
}

#include "engine/libs/animation/splayanimspec.h"
namespace NRadEngine {
inline unsigned int SAnimIdData::Valid() const { return (__int64)name != (__int64)kEmptySymbol && (__int64)animset != (__int64)kEmptySymbol; }
inline void SAnimIdData::FillSpec(SPlayAnimSpec &spec) const {
    spec.name = name;
    spec.animset = animset;
}
}
