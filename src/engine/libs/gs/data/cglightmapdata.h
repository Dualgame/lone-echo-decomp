#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SLightMapTextureNames; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SLightMapTextureNames {
public:
    ::NRadEngine::CSymbol64 lightmapid;
    ::NRadEngine::CSymbol64 ao0id;
    ::NRadEngine::CSymbol64 ao1id;
    ::NRadEngine::CSymbol64 dlocclusionid;
    ::NRadEngine::CSymbol64 poocclusionid;
    unsigned int IsEmpty();
};
}
static_assert(sizeof(::NRadEngine::SLightMapTextureNames) == 40, "sizeof NRadEngine::SLightMapTextureNames");
static_assert(offsetof(::NRadEngine::SLightMapTextureNames, lightmapid) == 0, "offsetof NRadEngine::SLightMapTextureNames::lightmapid");
static_assert(offsetof(::NRadEngine::SLightMapTextureNames, ao0id) == 8, "offsetof NRadEngine::SLightMapTextureNames::ao0id");
static_assert(offsetof(::NRadEngine::SLightMapTextureNames, ao1id) == 16, "offsetof NRadEngine::SLightMapTextureNames::ao1id");
static_assert(offsetof(::NRadEngine::SLightMapTextureNames, dlocclusionid) == 24, "offsetof NRadEngine::SLightMapTextureNames::dlocclusionid");
static_assert(offsetof(::NRadEngine::SLightMapTextureNames, poocclusionid) == 32, "offsetof NRadEngine::SLightMapTextureNames::poocclusionid");
namespace NRadEngine {
class CGLightMapData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::SLightMapTextureNames> lightmaps;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    void Reset();
};
}
static_assert(sizeof(::NRadEngine::CGLightMapData) == 56, "sizeof NRadEngine::CGLightMapData");
static_assert(offsetof(::NRadEngine::CGLightMapData, lightmaps) == 0, "offsetof NRadEngine::CGLightMapData::lightmaps");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline unsigned int SLightMapTextureNames::IsEmpty() {
    return lightmapid == kEmptySymbol && ao0id == kEmptySymbol && ao1id == kEmptySymbol && dlocclusionid == kEmptySymbol && poocclusionid == kEmptySymbol;
}
}
