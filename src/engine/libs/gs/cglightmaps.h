#pragma once

#include "engine/libs/containers/csimpletable.h"
#include <stddef.h>
namespace NRadEngine { class CGTextureResource; }
namespace NRadEngine { class CGLightMapData; }
namespace NRadEngine { struct SGLightMapTextureResources; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SGLightMapTextureResources {
public:
    ::NRadEngine::CGTextureResource * lobebasis;
    ::NRadEngine::CGTextureResource * ao0;
    ::NRadEngine::CGTextureResource * ao1;
    ::NRadEngine::CGTextureResource * dlocclusion;
    ::NRadEngine::CGTextureResource * pocclusion;
    SGLightMapTextureResources();
};
}
static_assert(sizeof(::NRadEngine::SGLightMapTextureResources) == 40, "sizeof NRadEngine::SGLightMapTextureResources");
static_assert(offsetof(::NRadEngine::SGLightMapTextureResources, lobebasis) == 0, "offsetof NRadEngine::SGLightMapTextureResources::lobebasis");
static_assert(offsetof(::NRadEngine::SGLightMapTextureResources, ao0) == 8, "offsetof NRadEngine::SGLightMapTextureResources::ao0");
static_assert(offsetof(::NRadEngine::SGLightMapTextureResources, ao1) == 16, "offsetof NRadEngine::SGLightMapTextureResources::ao1");
static_assert(offsetof(::NRadEngine::SGLightMapTextureResources, dlocclusion) == 24, "offsetof NRadEngine::SGLightMapTextureResources::dlocclusion");
static_assert(offsetof(::NRadEngine::SGLightMapTextureResources, pocclusion) == 32, "offsetof NRadEngine::SGLightMapTextureResources::pocclusion");
namespace NRadEngine {
class CGLightMaps {
public:
    static const ::NRadEngine::CSymbol64 kLightMapsTextureName;
    static const ::NRadEngine::CSymbol64 kLightMapAO0TextureName;
    static const ::NRadEngine::CSymbol64 kLightMapAO1TextureName;
    static const ::NRadEngine::CSymbol64 kLightMapDLOcclusionMapName;
    static const ::NRadEngine::CSymbol64 kLightMapPOcclusionMapName;
    const ::NRadEngine::CGLightMapData * data;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGLightMapTextureResources> resources;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGLightMapTextures> lightmaps;
    CGLightMaps();
    ~CGLightMaps();
    int Initialize(const ::NRadEngine::CGLightMapData &);
    int Shutdown();
    ::NRadEngine::SGLightMapTextures * LightMaps();
    const ::NRadEngine::SGLightMapTextures * LightMaps() const;
    unsigned __int64 NumLightMaps() const;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGLightMapTextures> & LightMapTable();
    static const ::NRadEngine::SGLightMapTextures * GetDefaultLightMaps();
};
}
static_assert(sizeof(::NRadEngine::CGLightMaps) == 72, "sizeof NRadEngine::CGLightMaps");
static_assert(offsetof(::NRadEngine::CGLightMaps, data) == 0, "offsetof NRadEngine::CGLightMaps::data");
static_assert(offsetof(::NRadEngine::CGLightMaps, resources) == 8, "offsetof NRadEngine::CGLightMaps::resources");
static_assert(offsetof(::NRadEngine::CGLightMaps, lightmaps) == 40, "offsetof NRadEngine::CGLightMaps::lightmaps");

#include "engine/libs/gs/cgengineuniforms.h"
inline ::NRadEngine::SGLightMapTextures * NRadEngine::CGLightMaps::LightMaps() { return lightmaps.Used() ? &lightmaps[0] : nullptr; }

namespace NRadEngine {
inline const SGLightMapTextures *CGLightMaps::LightMaps() const { return lightmaps.Used() ? &lightmaps[0] : nullptr; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGLightMapTextureResources::SGLightMapTextureResources() : lobebasis(nullptr), ao0(nullptr), ao1(nullptr), dlocclusion(nullptr) {}

inline unsigned __int64 NRadEngine::CGLightMaps::NumLightMaps() const { return lightmaps.Used(); }
