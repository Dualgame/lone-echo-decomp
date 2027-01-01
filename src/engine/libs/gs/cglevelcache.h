#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { struct SActorVisResult; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine {
class CGLevelCache {
public:
    ::NRadEngine::CTable<::NRadEngine::CGScene const *> levels;
    ::NRadEngine::CGScene * primary;
    ::NRadEngine::CSimpleTable<::NRadEngine::COBB> flattenedregions;
    ::NRadEngine::CSimpleTable<unsigned int> numregionsperlevel;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> flattenedspheres;
    ::NRadEngine::CSimpleTable<unsigned short> regionindices;
    ::NRadEngine::CSimpleTable<unsigned short> regionvpmasks;
    CGLevelCache();
    void FrameBegin();
    void AddLevel(const ::NRadEngine::CGScene *);
    void SetPrimary(const ::NRadEngine::CGScene *);
    const ::NRadEngine::CGScene * Primary() const;
    void FlattenRegions();
    void FreeFlattenedRegions();
    void QueryVisRegions(const ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> &, ::NRadEngine::CSimpleTable<::NRadEngine::SActorVisResult> &, unsigned __int64, unsigned __int64) const;
    unsigned int QueryActorVis(unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::SActorVisResult &) const;
    void QueryIrradiance(const ::NRadEngine::C3Vector &, ::NRadEngine::SGIrradianceQuery &, unsigned int) const;
    const ::NRadEngine::SGProbeResources * GetReflectionProbe(const ::NRadEngine::CSphere &, unsigned int, unsigned __int64 &, unsigned int) const;
    unsigned int HasVis() const;
    const ::NRadEngine::CTable<::NRadEngine::CGScene const *> & Levels() const;
};
}
static_assert(sizeof(::NRadEngine::CGLevelCache) == 224, "sizeof NRadEngine::CGLevelCache");
static_assert(offsetof(::NRadEngine::CGLevelCache, levels) == 0, "offsetof NRadEngine::CGLevelCache::levels");
static_assert(offsetof(::NRadEngine::CGLevelCache, primary) == 56, "offsetof NRadEngine::CGLevelCache::primary");
static_assert(offsetof(::NRadEngine::CGLevelCache, flattenedregions) == 64, "offsetof NRadEngine::CGLevelCache::flattenedregions");
static_assert(offsetof(::NRadEngine::CGLevelCache, numregionsperlevel) == 96, "offsetof NRadEngine::CGLevelCache::numregionsperlevel");
static_assert(offsetof(::NRadEngine::CGLevelCache, flattenedspheres) == 128, "offsetof NRadEngine::CGLevelCache::flattenedspheres");
static_assert(offsetof(::NRadEngine::CGLevelCache, regionindices) == 160, "offsetof NRadEngine::CGLevelCache::regionindices");
static_assert(offsetof(::NRadEngine::CGLevelCache, regionvpmasks) == 192, "offsetof NRadEngine::CGLevelCache::regionvpmasks");
inline const ::NRadEngine::CTable<::NRadEngine::CGScene const *> & NRadEngine::CGLevelCache::Levels() const { return levels; }

inline const ::NRadEngine::CGScene * NRadEngine::CGLevelCache::Primary() const { return primary; }
