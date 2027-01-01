#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/cglightmaps.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CGLightMaps::kLightMapsTextureName = RAD_SYM("k_ambient_lightmaps");
const CSymbol64 CGLightMaps::kLightMapAO0TextureName = RAD_SYM("k_ambient_lightmap_ao0");
const CSymbol64 CGLightMaps::kLightMapAO1TextureName = RAD_SYM("k_ambient_lightmap_ao1");
const CSymbol64 CGLightMaps::kLightMapDLOcclusionMapName = RAD_SYM("k_dirlight_occlusion_map");
const CSymbol64 CGLightMaps::kLightMapPOcclusionMapName = RAD_SYM("k_punctual_occlusion_map");
}
#include "engine/libs/gs/data/cglightmapdata.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
CGLightMaps::CGLightMaps() : data(NULL) {
}
}

NRadEngine::CGLightMaps::~CGLightMaps() {}

namespace NRadEngine {
int CGLightMaps::Initialize(const CGLightMapData &data_)
{
    data = &data_;
    unsigned __int64 count = data_.lightmaps.Used();
    if (count == 1 && const_cast<SLightMapTextureNames &>(data_.lightmaps[0]).IsEmpty())
        count = 0;
    resources.InitConstruct(count, 0, CMemoryContext::CurrentPtr());
    resources.SetUsed(count);
    lightmaps.InitConstruct(count, 0, CMemoryContext::CurrentPtr());
    lightmaps.SetUsed(count);
    CGlobal<CResourceLoader> loader(nullptr);
    CGlobal<CGEngineResources> engineresources(nullptr);
    for (unsigned __int64 scan = 0; scan < count; ++scan) {
        const SLightMapTextureNames &names = data_.lightmaps[scan];
        if (names.lightmapid != kEmptySymbol) {
            RAD_RETURN_ON_ERROR(loader->Load(resources[scan].lobebasis, names.lightmapid, static_cast<CGTextureResourceInit *>(nullptr)));
            lightmaps[scan].btextures = resources[scan].lobebasis->texture.texture;
        } else {
            lightmaps[scan].btextures = engineresources->DefaultGILightMap();
        }
        if (names.ao0id != kEmptySymbol) {
            RAD_RETURN_ON_ERROR(loader->Load(resources[scan].ao0, names.ao0id, static_cast<CGTextureResourceInit *>(nullptr)));
            lightmaps[scan].ao0 = resources[scan].ao0->texture.texture;
            RAD_RETURN_ON_ERROR(loader->Load(resources[scan].ao1, names.ao1id, static_cast<CGTextureResourceInit *>(nullptr)));
            lightmaps[scan].ao1 = resources[scan].ao1->texture.texture;
        } else {
            lightmaps[scan].ao0 = engineresources->DefaultAO0LightMap();
            lightmaps[scan].ao1 = engineresources->DefaultAO1LightMap();
        }
        if (names.dlocclusionid != kEmptySymbol) {
            RAD_RETURN_ON_ERROR(loader->Load(resources[scan].dlocclusion, names.dlocclusionid, static_cast<CGTextureResourceInit *>(nullptr)));
            lightmaps[scan].dirlightocclusion = resources[scan].dlocclusion->texture.texture;
        } else {
            lightmaps[scan].dirlightocclusion = engineresources->DefaultBakedShadowMap();
        }
        if (names.poocclusionid != kEmptySymbol) {
            RAD_RETURN_ON_ERROR(loader->Load(resources[scan].pocclusion, names.poocclusionid, static_cast<CGTextureResourceInit *>(nullptr)));
            lightmaps[scan].punctualocclusion = resources[scan].pocclusion->texture.texture;
        } else {
            lightmaps[scan].punctualocclusion = engineresources->DefaultPunctualShadowMap();
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CGLightMaps::Shutdown()
{
    if (!data)
        return 0;
    CGlobal<CResourceLoader> loader(nullptr);
    for (unsigned __int64 scan = 0, count = resources.Used(); scan < count; ++scan) {
        const SLightMapTextureNames &names = data->lightmaps[scan];
        if (names.lightmapid != kEmptySymbol && resources[scan].lobebasis)
            RAD_RETURN_ON_ERROR(loader->Unload(*resources[scan].lobebasis));
        if (names.ao0id != kEmptySymbol && resources[scan].ao0)
            RAD_RETURN_ON_ERROR(loader->Unload(*resources[scan].ao0));
        if (names.ao1id != kEmptySymbol && resources[scan].ao1)
            RAD_RETURN_ON_ERROR(loader->Unload(*resources[scan].ao1));
        if (names.dlocclusionid != kEmptySymbol && resources[scan].dlocclusion)
            RAD_RETURN_ON_ERROR(loader->Unload(*resources[scan].dlocclusion));
        if (names.poocclusionid != kEmptySymbol && resources[scan].pocclusion)
            RAD_RETURN_ON_ERROR(loader->Unload(*resources[scan].pocclusion));
    }
    resources.Reset(0);
    data = 0;
    return 0;
}
}

namespace NRadEngine {
const SGLightMapTextures *CGLightMaps::GetDefaultLightMaps() { return CGlobal<CGEngineResources>::Instance()->DefaultLightMaps(); }
}
