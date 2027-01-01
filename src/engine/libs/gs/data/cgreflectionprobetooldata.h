#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/data/cgreflectionprobemetadata.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGProbeBoundingBox; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { class CGReflectionProbeToolData; }
namespace NRadEngine {
class CGReflectionProbeToolData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SReflectionProbeMetaData metadata;
    ::NRadEngine::CTable<unsigned char> mapdata;
    int Serialize(::NRadEngine::CSerializer &);
    void Reset();
    void AddProbeData(const void *, unsigned __int64, unsigned int, const ::NRadEngine::SGProbeBoundingBox &, ::NRadEngine::ETextureFormat);
    void Append(const ::NRadEngine::CGReflectionProbeToolData &);
    unsigned __int64 NumProbes() const;
    unsigned int HasData() const;
    const void * MapDataForProbe(unsigned __int64, unsigned __int64 &) const;
};
}
static_assert(sizeof(::NRadEngine::CGReflectionProbeToolData) == 400, "sizeof NRadEngine::CGReflectionProbeToolData");
static_assert(offsetof(::NRadEngine::CGReflectionProbeToolData, metadata) == 0, "offsetof NRadEngine::CGReflectionProbeToolData::metadata");
static_assert(offsetof(::NRadEngine::CGReflectionProbeToolData, mapdata) == 344, "offsetof NRadEngine::CGReflectionProbeToolData::mapdata");
