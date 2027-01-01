#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class C3iVector; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SGVisOffsets {
public:
    unsigned int meshoffset;
    unsigned int nummeshes;
    unsigned int lightoffset;
    unsigned int numlights;
    unsigned int volumeoffset;
    unsigned int numvolumes;
    unsigned int regionoffset;
    unsigned int numregions;
    unsigned int actorboxoffset;
    unsigned int numactorboxes;
    unsigned int particleoffset;
    unsigned int numparticles;
    unsigned int gpuparticleoffset;
    unsigned int numgpuparticles;
    unsigned int decaloffset;
    unsigned int numdecals;
    unsigned int instanceoffset;
    unsigned int numinstances;
    SGVisOffsets();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGVisOffsets) == 72, "sizeof NRadEngine::SGVisOffsets");
static_assert(offsetof(::NRadEngine::SGVisOffsets, meshoffset) == 0, "offsetof NRadEngine::SGVisOffsets::meshoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, nummeshes) == 4, "offsetof NRadEngine::SGVisOffsets::nummeshes");
static_assert(offsetof(::NRadEngine::SGVisOffsets, lightoffset) == 8, "offsetof NRadEngine::SGVisOffsets::lightoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numlights) == 12, "offsetof NRadEngine::SGVisOffsets::numlights");
static_assert(offsetof(::NRadEngine::SGVisOffsets, volumeoffset) == 16, "offsetof NRadEngine::SGVisOffsets::volumeoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numvolumes) == 20, "offsetof NRadEngine::SGVisOffsets::numvolumes");
static_assert(offsetof(::NRadEngine::SGVisOffsets, regionoffset) == 24, "offsetof NRadEngine::SGVisOffsets::regionoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numregions) == 28, "offsetof NRadEngine::SGVisOffsets::numregions");
static_assert(offsetof(::NRadEngine::SGVisOffsets, actorboxoffset) == 32, "offsetof NRadEngine::SGVisOffsets::actorboxoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numactorboxes) == 36, "offsetof NRadEngine::SGVisOffsets::numactorboxes");
static_assert(offsetof(::NRadEngine::SGVisOffsets, particleoffset) == 40, "offsetof NRadEngine::SGVisOffsets::particleoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numparticles) == 44, "offsetof NRadEngine::SGVisOffsets::numparticles");
static_assert(offsetof(::NRadEngine::SGVisOffsets, gpuparticleoffset) == 48, "offsetof NRadEngine::SGVisOffsets::gpuparticleoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numgpuparticles) == 52, "offsetof NRadEngine::SGVisOffsets::numgpuparticles");
static_assert(offsetof(::NRadEngine::SGVisOffsets, decaloffset) == 56, "offsetof NRadEngine::SGVisOffsets::decaloffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numdecals) == 60, "offsetof NRadEngine::SGVisOffsets::numdecals");
static_assert(offsetof(::NRadEngine::SGVisOffsets, instanceoffset) == 64, "offsetof NRadEngine::SGVisOffsets::instanceoffset");
static_assert(offsetof(::NRadEngine::SGVisOffsets, numinstances) == 68, "offsetof NRadEngine::SGVisOffsets::numinstances");
namespace NRadEngine {
class CGVisibilityData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<unsigned int> visdata;
    ::NRadEngine::CTable<::NRadEngine::C3iVector> sectorcelldims;
    ::NRadEngine::CTable<::NRadEngine::COBB> sectorobbs;
    ::NRadEngine::CTable<::NRadEngine::COBB> regionboxes;
    ::NRadEngine::CTable<unsigned int> shadowvisdata;
    ::NRadEngine::CTable<unsigned int> cascadevisdata;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> cascadelights;
    ::NRadEngine::SGVisOffsets offsets;
    unsigned int cellstringsize;
    unsigned int numshadowlights;
    CGVisibilityData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned int IsValid();
    void Reset();
    void AddSectorData(const ::NRadEngine::CTable<unsigned int> &, const ::NRadEngine::CTable<unsigned int> &, unsigned int, unsigned int, unsigned int, const ::NRadEngine::COBB &);
    unsigned __int64 TotalNumCells() const;
    unsigned __int64 VisibilityStringSize() const;
    unsigned __int64 ShadowVisibilityStringSize() const;
    unsigned __int64 CascadeVisibilityStringSize() const;
    unsigned __int64 NumCascadeLights() const;
};
}
static_assert(sizeof(::NRadEngine::CGVisibilityData) == 472, "sizeof NRadEngine::CGVisibilityData");
static_assert(offsetof(::NRadEngine::CGVisibilityData, visdata) == 0, "offsetof NRadEngine::CGVisibilityData::visdata");
static_assert(offsetof(::NRadEngine::CGVisibilityData, sectorcelldims) == 56, "offsetof NRadEngine::CGVisibilityData::sectorcelldims");
static_assert(offsetof(::NRadEngine::CGVisibilityData, sectorobbs) == 112, "offsetof NRadEngine::CGVisibilityData::sectorobbs");
static_assert(offsetof(::NRadEngine::CGVisibilityData, regionboxes) == 168, "offsetof NRadEngine::CGVisibilityData::regionboxes");
static_assert(offsetof(::NRadEngine::CGVisibilityData, shadowvisdata) == 224, "offsetof NRadEngine::CGVisibilityData::shadowvisdata");
static_assert(offsetof(::NRadEngine::CGVisibilityData, cascadevisdata) == 280, "offsetof NRadEngine::CGVisibilityData::cascadevisdata");
static_assert(offsetof(::NRadEngine::CGVisibilityData, cascadelights) == 336, "offsetof NRadEngine::CGVisibilityData::cascadelights");
static_assert(offsetof(::NRadEngine::CGVisibilityData, offsets) == 392, "offsetof NRadEngine::CGVisibilityData::offsets");
static_assert(offsetof(::NRadEngine::CGVisibilityData, cellstringsize) == 464, "offsetof NRadEngine::CGVisibilityData::cellstringsize");
static_assert(offsetof(::NRadEngine::CGVisibilityData, numshadowlights) == 468, "offsetof NRadEngine::CGVisibilityData::numshadowlights");

namespace NRadEngine {
inline unsigned __int64 CGVisibilityData::VisibilityStringSize() const { return cellstringsize; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGVisOffsets::SGVisOffsets() : meshoffset(0), nummeshes(0), lightoffset(0), numlights(0), volumeoffset(0), numvolumes(0), regionoffset(0), numregions(0), actorboxoffset(0), numactorboxes(0), particleoffset(0), numparticles(0), gpuparticleoffset(0), numgpuparticles(0), decaloffset(0), numdecals(0), instanceoffset(0), numinstances(0) {}

inline unsigned __int64 NRadEngine::CGVisibilityData::NumCascadeLights() const { return cascadelights.Used(); }
