#include "engine/libs/gs/cgvisibility.h"
#include "engine/libs/gs/data/cgvisibilitydata.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"

namespace NRadEngine {
static unsigned __int64 GetIntersectedCell(const C3Vector &pos, const CGVisibilityData &data, unsigned __int64 sector, unsigned __int64 &cellsqueried)
{
    unsigned __int64 cell = (unsigned __int64)-1;
    const COBB &obb = data.sectorobbs[sector];
    const C3iVector &dims = data.sectorcelldims[sector];
    C3Vector localpos = pos;
    C44Matrix sectortoworld;
    obb.Orientation().ToRotationMatrix(sectortoworld);
    sectortoworld.Row3AsVec3() = obb.Center();
    const C44Matrix worldtosector = sectortoworld.Inverse();
    localpos = localpos * worldtosector;
    const CBox box(-obb.HalfDims(), obb.HalfDims());
    if (box.Encloses(localpos)) {
        const C3Vector boxdims(box.Width(), box.Height(), box.Depth());
        const C3Vector numcells((float)dims.x, (float)dims.y, (float)dims.z);
        C3Vector cellpos = (localpos - box.b) / boxdims;
        cellpos *= numcells;
        const int x = CMath::Clamp((int)cellpos.x, 0, dims.x - 1);
        const int y = CMath::Clamp((int)cellpos.y, 0, dims.y - 1);
        const int z = CMath::Clamp((int)cellpos.z, 0, dims.z - 1);
        const unsigned __int64 slice = z * (dims.x * dims.y);
        const unsigned __int64 row = y * dims.x;
        cell = cellsqueried + (x + row + slice);
    }
    cellsqueried += dims.x * dims.y * dims.z;
    return cell;
}
}

namespace NRadEngine {
static unsigned int QuerySector(const C3Vector &pos, const CGVisibilityData &data, unsigned __int64 sector, unsigned __int64 &cellsqueried, CSimpleTable<CFlagsT<unsigned int, 1> > &visstr,
                                CSimpleTable<CFlagsT<unsigned int, 1> > &cascadevisstr, CSimpleTable<CFlagsT<unsigned int, 1> > *shadowvisstr)
{
    const unsigned __int64 cell = GetIntersectedCell(pos, data, sector, cellsqueried);
    if (cell != (unsigned __int64)-1) {
        const unsigned __int64 offset = cell * data.VisibilityStringSize();
        const unsigned __int64 cascadeoffset = offset * data.NumCascadeLights();
        const unsigned __int64 shadowoffset = offset * data.numshadowlights;
        const unsigned __int64 size = visstr.Used();
        for (unsigned __int64 i = 0; i < size; ++i)
            visstr[i] = visstr[i].Flags() | data.visdata[offset + i];
        const unsigned __int64 cascadesize = cascadevisstr.Used();
        for (unsigned __int64 i = 0; i < cascadesize; ++i)
            cascadevisstr[i] = cascadevisstr[i].Flags() | data.cascadevisdata[cascadeoffset + i];
        const unsigned __int64 shadowsize = shadowvisstr == nullptr ? 0 : shadowvisstr->Used();
        for (unsigned __int64 i = 0; i < shadowsize; ++i)
            (*shadowvisstr)[i] = (*shadowvisstr)[i].Flags() | data.shadowvisdata[shadowoffset + i];
        return 1;
    }
    return 0;
}
}
namespace NRadEngine {
void CGVisibility::Initialize(const CGVisibilityData &a0) { visdata = &a0; }
}

namespace NRadEngine {
void CGVisibility::Shutdown() { visdata = nullptr; }
}

namespace NRadEngine {

void CGVisibility::Query(const C3Vector &campos, CSimpleTable<CFlagsT<unsigned int, 1> > &visstr, CSimpleTable<CFlagsT<unsigned int, 1> > &cascadevisstr,
                         CSimpleTable<CFlagsT<unsigned int, 1> > *shadowvisstr, unsigned int allvisible, const C3Vector *secondarypos) const
{
    const unsigned __int64 size = visstr.Used();
    const unsigned __int64 cascadesize = cascadevisstr.Used();
    const unsigned __int64 shadowsize = shadowvisstr == nullptr ? 0 : shadowvisstr->Used();
    if (!visdata || (size == 0 && cascadesize == 0 && shadowsize == 0))
        return;
    const unsigned __int64 numsectors = visdata->sectorobbs.Used();
    if (numsectors == 0)
        return;

    C3Vector querypos = campos;
    for (unsigned __int64 i = 0; i < size; ++i)
        visstr[i] = 0;
    for (unsigned __int64 i = 0; i < cascadesize; ++i)
        cascadevisstr[i] = 0;
    for (unsigned __int64 i = 0; i < shadowsize; ++i)
        (*shadowvisstr)[i] = 0;

    unsigned __int64 cellsqueried = 0;
    unsigned int success = 0;
    for (unsigned __int64 i = 0; i < numsectors; ++i) {
        const unsigned int querysuccess = QuerySector(querypos, *visdata, i, cellsqueried, visstr, cascadevisstr, shadowvisstr);
        success = success || querysuccess;
    }
    if (!success && secondarypos) {
        querypos = *secondarypos;
        cellsqueried = 0;
        for (unsigned __int64 i = 0; i < numsectors; ++i) {
            const unsigned int querysuccess = QuerySector(querypos, *visdata, i, cellsqueried, visstr, cascadevisstr, shadowvisstr);
            success = success || querysuccess;
        }
    }
    if (!success && allvisible) {
        for (unsigned __int64 i = 0; i < size; ++i)
            visstr[i] = 0xffffffff;
        for (unsigned __int64 i = 0; i < cascadesize; ++i)
            cascadevisstr[i] = 0xffffffff;
        for (unsigned __int64 i = 0; i < shadowsize; ++i)
            (*shadowvisstr)[i] = 0xffffffff;
    }
}
}

namespace NRadEngine {
void CGVisibility::QueryShadowLight(unsigned int shadowlightidx, const CSimpleTable<CFlagsT<unsigned int, 1> > &shadowvisstr, const CFlagsT<unsigned int, 1> *&visstr) const
{
    visstr = 0;
    if (!visdata || visdata->numshadowlights == 0)
        return;
    const unsigned int offset = visdata->cellstringsize * shadowlightidx;
    if (offset < shadowvisstr.Used())
        visstr = &shadowvisstr[offset];
}
}

namespace NRadEngine {
void CGVisibility::GetVisibleRegions(const CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &visstrs, CSimpleTable<COBB> &outregions, CSimpleTable<unsigned short> &vpmasks) const
{
    if (visdata && visstrs.Used()) {
        const CTable<COBB> &regionboxes = visdata->regionboxes;
        const unsigned __int64 numregions = regionboxes.Used();
        const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
        for (unsigned __int64 regionidx = 0; regionidx < numregions; ++regionidx) {
            const COBB &regionbox = regionboxes[regionidx];
            const unsigned __int64 stridx = visdata->offsets.regionoffset + regionidx;
            unsigned short vpmask = 0;
            for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
                if (visstrs[vpidx][stridx / 32].True_(stridx % 32))
                    vpmask |= 1 << vpidx;
            }
            if (vpmask) {
                outregions.Grow(regionbox);
                vpmasks.Grow(vpmask);
            }
        }
    }
}
}

namespace NRadEngine {
SActorVisResult CGVisibility::ActorQuery(unsigned int visboxidx, const CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &visstrs) const {
    SActorVisResult result;
    if (!visdata || visstrs.Used() == 0) return result;
    {
        const unsigned __int64 idx = visdata->offsets.actorboxoffset + visboxidx;
        const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (visstrs[vpidx][idx >> 5].True_(idx & 31)) result.vpmask |= 1 << vpidx;
        }
    }
    return result;
}
}

namespace NRadEngine {
unsigned __int64 CGVisibility::GetCascadeLightOffset(const C3Vector &lightdir) const {
    if (!visdata || !visdata->cascadevisdata.Used())
        return (unsigned __int64)-1;
    const unsigned __int64 numcascadelights = visdata->cascadelights.Used();
    for (unsigned __int64 i = 0; i < numcascadelights; i++)
    {
        if (CMath::FuzzyCmpEQ(visdata->cascadelights[i].x, lightdir.x, 4.76837158e-07f) &&
            CMath::FuzzyCmpEQ(visdata->cascadelights[i].y, lightdir.y, 4.76837158e-07f) &&
            CMath::FuzzyCmpEQ(visdata->cascadelights[i].z, lightdir.z, 4.76837158e-07f))
        {
            return visdata->cellstringsize * i;
        }
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
inline unsigned __int64 CGVisibility::NumVisObjects() const
{
    if (!visdata)
        return 0;
    const SGVisOffsets &offsets = visdata->offsets;
    return offsets.numinstances + offsets.numdecals + offsets.numgpuparticles + offsets.numparticles + offsets.numactorboxes + offsets.numregions + offsets.numvolumes + offsets.numlights + offsets.nummeshes;
}
}

namespace NRadEngine {
unsigned __int64 CGVisibility::VisibilityStringSize() const
{
    if (!visdata)
        return 0;
    return CMath::Max((unsigned __int64)visdata->cellstringsize, (NumVisObjects() + 31) / 32);
}
}

namespace NRadEngine {
unsigned __int64 CGVisibility::ShadowVisibilityStringSize() const
{
    if (!visdata)
        return 0;
    return (unsigned __int64)visdata->numshadowlights * visdata->cellstringsize;
}
}

namespace NRadEngine {
unsigned __int64 CGVisibility::CascadeVisibilityStringSize() const
{
    if (!visdata || visdata->cascadevisdata.Used() == 0)
        return 0;
    return visdata->cellstringsize * visdata->cascadelights.Used();
}
}
