#pragma once

#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SComponentResourceRef; }
namespace NRadEngine {
struct SComponentResourceRef {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 componenttype;
    ::NRadEngine::CSymbol64 resourcename;
    static __int64 Compare(const ::NRadEngine::SComponentResourceRef &, const ::NRadEngine::SComponentResourceRef &);
    unsigned int operator==(const ::NRadEngine::SComponentResourceRef &) const;
    unsigned int operator!=(const ::NRadEngine::SComponentResourceRef &) const;
    unsigned int operator>(const ::NRadEngine::SComponentResourceRef &) const;
    unsigned int operator>=(const ::NRadEngine::SComponentResourceRef &) const;
    unsigned int operator<(const ::NRadEngine::SComponentResourceRef &) const;
    unsigned int operator<=(const ::NRadEngine::SComponentResourceRef &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SComponentResourceRef) == 16, "sizeof NRadEngine::SComponentResourceRef");
static_assert(offsetof(::NRadEngine::SComponentResourceRef, componenttype) == 0, "offsetof NRadEngine::SComponentResourceRef::componenttype");
static_assert(offsetof(::NRadEngine::SComponentResourceRef, resourcename) == 8, "offsetof NRadEngine::SComponentResourceRef::resourcename");
namespace NRadEngine {
struct SComponentSpaceData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 actordata;
    ::NRadEngine::CSet<::NRadEngine::SComponentResourceRef,::NRadEngine::CTable> componentsetrefs;
    void Detach();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SComponentSpaceData) == 64, "sizeof NRadEngine::SComponentSpaceData");
static_assert(offsetof(::NRadEngine::SComponentSpaceData, actordata) == 0, "offsetof NRadEngine::SComponentSpaceData::actordata");
static_assert(offsetof(::NRadEngine::SComponentSpaceData, componentsetrefs) == 8, "offsetof NRadEngine::SComponentSpaceData::componentsetrefs");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SComponentResourceRef::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(componenttype);
    RAD_INSPECT(resourcename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SComponentSpaceData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actordata);
    RAD_INSPECT(componentsetrefs);
    return 0;
}
}

namespace NRadEngine {
inline void SComponentSpaceData::Detach() {
    actordata = kEmptySymbol;
    componentsetrefs.Detach();
}
}
