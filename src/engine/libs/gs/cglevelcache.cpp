#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cgscene.h"

#include "engine/libs/gs/cglevelcache.h"
#include "gs/cglevelcache.h"
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
#include "numerics/cobb.h"
#include "numerics/csphere.h"
#include "gs/cgvisibility.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include <float.h>

namespace NRadEngine {
CGLevelCache::CGLevelCache()
    : levels(CMemParmsT<unsigned __int64>(0x10, 0, CMemoryContext::CurrentPtr())), primary(0)
{
}
}

void NRadEngine::CGLevelCache::FrameBegin() { levels.RemoveAll(); }

namespace NRadEngine {
void CGLevelCache::AddLevel(const CGScene *level)
{
    levels.Grow(level);
}
}

namespace NRadEngine {
static void FlattenRegions_(const CTable<const CGScene *> &levels, CSimpleTable<COBB> &flattenedregions, CSimpleTable<unsigned int> &numregions, CSimpleTable<CSphere> &spheres,
                            CSimpleTable<unsigned short> &indices, CSimpleTable<unsigned short> &vpmasks)
{
    unsigned __int64 numspheres = 0;
    RAD_ASSERT(flattenedregions.Used() < kMaxRegions);
    const unsigned __int64 numlevels = levels.Used();
    for (unsigned __int64 levelidx = 0; levelidx < numlevels; ++levelidx) {
        const CGScene *scene = levels[levelidx];
        const unsigned __int64 firstregion = flattenedregions.Used();
        scene->GetVisibleRegions(flattenedregions, vpmasks);
        numregions.Grow((unsigned int)(flattenedregions.Used() - firstregion));
        CTransfQ transf(C3Vector(0.0f), CQuaternion(), 1.0f);
        transf.From(scene->Transform());
        for (unsigned __int64 i = firstregion; i < flattenedregions.Used(); ++i) {
            const COBB region = flattenedregions[i];
            flattenedregions[i] = region.Transform(transf);
            const unsigned short vpmask = vpmasks[i];
            if (!vpmask)
                continue;
            const CSphere sphere = CSphere::Bounding(flattenedregions[i]);
            spheres[numspheres] = sphere;
            unsigned short regionidx = uint16_(i);
            regionidx |= (unsigned short)(levelidx << 12);
            indices[numspheres] = regionidx;
            ++numspheres;
        }
    }
    spheres.SetUsed(numspheres);
    indices.SetUsed(numspheres);
}

}

namespace NRadEngine {
void CGLevelCache::FlattenRegions()
{
    unsigned __int64 numregions = 0;
    const unsigned __int64 numlevels = levels.Used();
    for (unsigned __int64 i = 0; i < numlevels; ++i)
        numregions += levels[i]->NumRegions();
    CGlobal<CGDynInstanceManager> instancemanager(nullptr);
    if (numregions == 0) {
        instancemanager->SetVisibleRegions(nullptr, nullptr, nullptr, 0, 0);
        return;
    }
    RAD_ASSERT(CGlobalStackAlloc::Instance() != 0);
    CStackAllocator *stackalloc = CThreadData<CStackAllocator, 0>::Instance();
    flattenedregions.AllocTemp(*stackalloc, numregions);
    numregionsperlevel.AllocTemp(*stackalloc, numlevels);
    flattenedspheres.AllocTemp(*stackalloc, numregions);
    flattenedspheres.SetUsed(numregions);
    regionindices.AllocTemp(*stackalloc, numregions);
    regionindices.SetUsed(numregions);
    regionvpmasks.AllocTemp(*stackalloc, numregions);
    FlattenRegions_(levels, flattenedregions, numregionsperlevel, flattenedspheres, regionindices, regionvpmasks);
    instancemanager->SetVisibleRegions(regionindices.Get(), flattenedregions.Get(), regionvpmasks.Get(), regionindices.Used(), numregions);
}
}

namespace NRadEngine {
void CGLevelCache::FreeFlattenedRegions() {
    CStackAllocator &salloc = *CThreadData<CStackAllocator, 0>::Instance();
    flattenedregions.FreeTemp(salloc);
    numregionsperlevel.FreeTemp(salloc);
    flattenedspheres.FreeTemp(salloc);
    regionindices.FreeTemp(salloc);
    regionvpmasks.FreeTemp(salloc);
}
}

namespace NRadEngine {
void CGLevelCache::QueryVisRegions(const CSimpleTable<CSphere> &spheres, CSimpleTable<SActorVisResult> &visresults, unsigned __int64 startidx, unsigned __int64 endidx) const {
    if (!flattenedregions.Used()) {
        for (SActorVisResult &r : visresults)
            r.vpmask = 0;
        return;
    }

    for (unsigned __int64 sphereidx = startidx; sphereidx < endidx; ++sphereidx) {
        SActorVisResult &result = visresults[sphereidx];
        unsigned short vpmask = 0;
        const CSphere &sphere = spheres[sphereidx];
        for (unsigned __int64 i = 0; i < flattenedspheres.Used(); ++i) {
            unsigned short regionindex = regionindices[i];
            regionindex &= 0xfff;
            if (!flattenedspheres[i].Intersects(sphere))
                continue;
            const COBB &region = flattenedregions[regionindex];
            if (!region.Intersects(sphere))
                continue;
            vpmask = regionvpmasks[regionindex];
            break;
        }
        result.vpmask &= vpmask;
    }
}
}

namespace NRadEngine {
unsigned int CGLevelCache::QueryActorVis(unsigned int visboxidx, CSymbol64 levelname, SActorVisResult &result) const {
    const unsigned __int64 numlevels = levels.Used();
    for (unsigned __int64 i = 0; i < numlevels; ++i) {
        if (levels[i]->Name() == levelname) {
            SActorVisResult actorvis = levels[i]->QueryActorVis(visboxidx);
            result.vpmask &= actorvis.vpmask;
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CGLevelCache::QueryIrradiance(const C3Vector &pos, SGIrradianceQuery &query, unsigned int viewportmask) const {
    query.Reset();
    float distancesq = 3.402823466e+38f;
    unsigned __int64 volumeindex = 0xffffffffffffffff;
    unsigned __int64 levelindex = 0xffffffffffffffff;
    float density = 0.0f;
    const unsigned __int64 numlevels = levels.Used();
    for (unsigned __int64 i = 0; i < numlevels; ++i) {
        if (!(levels[i]->ViewportMask() & viewportmask))
            continue;
        float scenedistsq = 3.402823466e+38f;
        unsigned __int64 scenevolumeindex = 0xffffffffffffffff;
        float scenedensity = 0.0f;
        levels[i]->QueryIrradianceDistance(pos, scenedistsq, scenedensity, scenevolumeindex);
        if (scenedistsq < distancesq) {
            distancesq = scenedistsq;
            volumeindex = scenevolumeindex;
            levelindex = i;
            density = scenedensity;
        } else if (scenedistsq == distancesq && scenedensity > density) {
            volumeindex = scenevolumeindex;
            levelindex = i;
            density = scenedensity;
        }
    }
    if (levelindex == 0xffffffffffffffff || volumeindex == 0xffffffffffffffff) {
        query.irradiancetextures = CGIrradianceVolumes::GetDefaultIrradiance();
        query.irradiancecbuffer = &CGIrradianceVolumes::GetDefaultIrradianceCB();
        query.basistype = 1;
        query.basiscount = 9;
        query.dirlightinfluencetype = 1;
        query.volumeindex = 0xffffffff;
        if (levels.Used() > 0 && levels[0]->PrimaryDirLightIndex() < 7)
            query.dirlightidx = levels[0]->PrimaryDirLightIndex();
    } else {
        levels[levelindex]->GetIrradiance(volumeindex, query);
    }
}
}

namespace NRadEngine {
const SGProbeResources *CGLevelCache::GetReflectionProbe(const CSphere &sphere, unsigned int checkvolumes, unsigned __int64 &probeidx, unsigned int vpmask) const {
    const SGProbeResources *probes = 0;
    probeidx = (unsigned __int64)-1;
    const unsigned __int64 numlevels = levels.Used();
    float mindist = FLT_MAX;
    for (unsigned __int64 i = 0; i < numlevels; ++i) {
        if (!(levels[i]->ViewportMask() & vpmask))
            continue;
        const SGProbeResources *query = 0;
        unsigned __int64 idx = (unsigned __int64)-1;
        query = levels[i]->GetReflectionProbe(sphere, checkvolumes, idx, mindist);
        if (query) {
            probes = query;
            probeidx = idx;
        }
    }
    if (!probes)
        probes = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
    return probes;
}
}

namespace NRadEngine {
inline unsigned int CGScene::HasVisibility() const { return visdata.NumSectors() > 0; }
unsigned int CGLevelCache::HasVis() const
{
    unsigned int hasvis = 0;
    for (unsigned __int64 i = 0; i < levels.Used(); ++i)
        hasvis = hasvis || levels[i]->HasVisibility();
    return hasvis;
}
}
