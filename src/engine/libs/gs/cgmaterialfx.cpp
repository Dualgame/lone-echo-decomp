#include "gs/cgmaterialfx.h"
#include "error/errormacros.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgmaterialfxresource.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"

namespace NRadEngine {
int CGMaterialFX::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    int erval = LoadResource<CGMaterialFXResource>(assetid, 0);
    if (erval)
        return erval;
    if (recursiveload && CGS::Initialized()) {
        const CGMaterialFXResource *fxresource = Resource();
        const CGMaterialFXData &fxdata = fxresource->Data();
        const CGMaterialFXData::SDamageEffect &bulletdata = fxdata.damage[fxdata.effdamage.bullethit];
        erval = bullethit.heightmap.Load(bulletdata.heightmapid, 1);
        if (erval)
            return erval;
        erval = bullethit.layerblendmap.Load(bulletdata.layerblendmapid, 1);
        if (erval)
            return erval;
        const CGMaterialFXData::SDamageEffect &shotgundata = fxdata.damage[fxdata.effdamage.shotgunhit];
        erval = shotgunhit.heightmap.Load(shotgundata.heightmapid, 1);
        if (erval)
            return erval;
        erval = shotgunhit.layerblendmap.Load(shotgundata.layerblendmapid, 1);
        if (erval)
            return erval;
        erval = largescorch.Load(fxdata.scorch[fxdata.effdamage.largescorch].scorchmapid, 1);
        if (erval)
            return erval;
        erval = smallscorch.Load(fxdata.scorch[fxdata.effdamage.smallscorch].scorchmapid, 1);
        if (erval)
            return erval;
        erval = thermitecloudscorch.Load(fxdata.scorch[fxdata.effdamage.thermitecloudscorch].scorchmapid, 1);
        if (erval)
            return erval;
        erval = triplebarrelscorch.Load(fxdata.scorch[fxdata.effdamage.triplebarrelscorch].scorchmapid, 1);
        if (erval)
            return erval;
        texturesloaded = 1;
    }
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CGMaterialFX::Unload(unsigned int recursiveunload)
{
    if (texturesloaded) {
        RAD_RETURN_ON_ERROR(bullethit.heightmap.Unload(1));
        RAD_RETURN_ON_ERROR(bullethit.layerblendmap.Unload(1));
        RAD_RETURN_ON_ERROR(shotgunhit.heightmap.Unload(1));
        RAD_RETURN_ON_ERROR(shotgunhit.layerblendmap.Unload(1));
        RAD_RETURN_ON_ERROR(largescorch.Unload(1));
        RAD_RETURN_ON_ERROR(smallscorch.Unload(1));
        RAD_RETURN_ON_ERROR(thermitecloudscorch.Unload(1));
        RAD_RETURN_ON_ERROR(triplebarrelscorch.Unload(1));
        texturesloaded = 0;
    }
    RAD_RETURN_ON_ERROR(CResourceInstance::Unload(1));
    return 0;
}
}

namespace NRadEngine {
int CGMaterialFX::Initialize() {
    if (texturesloaded) {
        RAD_RETURN_ON_ERROR(bullethit.heightmap.Initialize());
        RAD_RETURN_ON_ERROR(bullethit.layerblendmap.Initialize());
        RAD_RETURN_ON_ERROR(shotgunhit.heightmap.Initialize());
        RAD_RETURN_ON_ERROR(shotgunhit.layerblendmap.Initialize());
        RAD_RETURN_ON_ERROR(largescorch.Initialize());
        RAD_RETURN_ON_ERROR(smallscorch.Initialize());
        RAD_RETURN_ON_ERROR(thermitecloudscorch.Initialize());
        RAD_RETURN_ON_ERROR(triplebarrelscorch.Initialize());
    }
    return CResourceInstance::Initialize();
}
}

namespace NRadEngine {
int CGMaterialFX::Shutdown() {
    if (texturesloaded) {
        RAD_RETURN_ON_ERROR(bullethit.heightmap.Shutdown());
        RAD_RETURN_ON_ERROR(bullethit.layerblendmap.Shutdown());
        RAD_RETURN_ON_ERROR(shotgunhit.heightmap.Shutdown());
        RAD_RETURN_ON_ERROR(shotgunhit.layerblendmap.Shutdown());
        RAD_RETURN_ON_ERROR(largescorch.Shutdown());
        RAD_RETURN_ON_ERROR(smallscorch.Shutdown());
        RAD_RETURN_ON_ERROR(thermitecloudscorch.Shutdown());
        RAD_RETURN_ON_ERROR(triplebarrelscorch.Shutdown());
    }
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
void CGMaterialFX::GetDamageDecalTextures(unsigned int subtype, const SGTexture *&texture0, const SGTexture *&texture1) const
{
    if (subtype == 0) {
        texture0 = bullethit.HeightMap();
        texture1 = bullethit.LayerBlendMap();
    } else if (subtype == 1) {
        texture0 = shotgunhit.HeightMap();
        texture1 = shotgunhit.LayerBlendMap();
    }
}
}

namespace NRadEngine {
const SGTexture *CGMaterialFX::GetScorchDecalTexture(unsigned int subtype)
{
    if (subtype == 0)
        return LargeScorchMap();
    if (subtype == 1)
        return SmallScorchMap();
    if (subtype == 2)
        return ThermiteCloudScorchMap();
    if (subtype == 3)
        return TripleBarrelScorchMap();
    return 0;
}
}

namespace NRadEngine {
inline const SGTexture *CGMaterialFX::SDamage::LayerBlendMap() const { return layerblendmap.Texture(); }
inline const SGTexture *CGMaterialFX::LargeScorchMap() const { return largescorch.Texture(); }
inline const SGTexture *CGMaterialFX::SmallScorchMap() const { return smallscorch.Texture(); }
inline const SGTexture *CGMaterialFX::ThermiteCloudScorchMap() const { return thermitecloudscorch.Texture(); }
inline const SGTexture *CGMaterialFX::TripleBarrelScorchMap() const { return triplebarrelscorch.Texture(); }
const CGMaterialFXData &CGMaterialFX::Data() const
{
    return static_cast<const CGMaterialFXResource *>(resource)->Data();
}
}
