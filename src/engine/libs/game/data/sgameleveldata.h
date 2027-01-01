#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine {
struct SGameLevelData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 parent;
    ::NRadEngine::CSymbol64 primarycheckpoint;
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> radsources;
    ::NRadEngine::CSymbol64 componentspace;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> patchlist;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> volumes;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> enterportals;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> exitportals;
    unsigned int SetFsNode() const;
    unsigned int IgnoreTranslate() const;
    void Detach()
    {
    	parent = kEmptySymbol;
    	primarycheckpoint = kEmptySymbol;
    	radsources.Detach();
    	componentspace = kEmptySymbol;
    	patchlist.Detach();
    	volumes.Detach();
    	enterportals.Detach();
    	exitportals.Detach();
    }
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGameLevelData) == 312, "sizeof NRadEngine::SGameLevelData");
static_assert(offsetof(::NRadEngine::SGameLevelData, parent) == 0, "offsetof NRadEngine::SGameLevelData::parent");
static_assert(offsetof(::NRadEngine::SGameLevelData, primarycheckpoint) == 8, "offsetof NRadEngine::SGameLevelData::primarycheckpoint");
static_assert(offsetof(::NRadEngine::SGameLevelData, flags) == 16, "offsetof NRadEngine::SGameLevelData::flags");
static_assert(offsetof(::NRadEngine::SGameLevelData, radsources) == 24, "offsetof NRadEngine::SGameLevelData::radsources");
static_assert(offsetof(::NRadEngine::SGameLevelData, componentspace) == 80, "offsetof NRadEngine::SGameLevelData::componentspace");
static_assert(offsetof(::NRadEngine::SGameLevelData, patchlist) == 88, "offsetof NRadEngine::SGameLevelData::patchlist");
static_assert(offsetof(::NRadEngine::SGameLevelData, volumes) == 144, "offsetof NRadEngine::SGameLevelData::volumes");
static_assert(offsetof(::NRadEngine::SGameLevelData, enterportals) == 200, "offsetof NRadEngine::SGameLevelData::enterportals");
static_assert(offsetof(::NRadEngine::SGameLevelData, exitportals) == 256, "offsetof NRadEngine::SGameLevelData::exitportals");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGameLevelData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(parent);
    RAD_INSPECT(primarycheckpoint);
    RAD_INSPECT(flags);
    RAD_INSPECT(radsources);
    RAD_INSPECT(componentspace);
    RAD_INSPECT(patchlist);
    RAD_INSPECT(volumes);
    RAD_INSPECT(enterportals);
    RAD_INSPECT(exitportals);
    return 0;
}
}

inline unsigned int NRadEngine::SGameLevelData::IgnoreTranslate() const { return flags.True(2); }
inline unsigned int NRadEngine::SGameLevelData::SetFsNode() const { return flags.True(1); }

namespace NRadEngine {
}
