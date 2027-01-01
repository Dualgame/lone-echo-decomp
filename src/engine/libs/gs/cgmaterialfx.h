#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGMaterialFXData; }
namespace NRadEngine { class CGMaterialFXResource; }
namespace NRadEngine {
class CGMaterialFX : public ::NRadEngine::CResourceInstance {
public:
    struct SDamage;
    struct SDamage {
    public:
        ::NRadEngine::CGTexture heightmap;
        ::NRadEngine::CGTexture layerblendmap;
        const ::NRadEngine::SGTexture * HeightMap() const;
        const ::NRadEngine::SGTexture * LayerBlendMap() const;
    };
    ::NRadEngine::CGMaterialFX::SDamage bullethit;
    ::NRadEngine::CGMaterialFX::SDamage shotgunhit;
    ::NRadEngine::CGTexture largescorch;
    ::NRadEngine::CGTexture smallscorch;
    ::NRadEngine::CGTexture thermitecloudscorch;
    ::NRadEngine::CGTexture triplebarrelscorch;
    unsigned int texturesloaded;
    ::NRadEngine::SPad<4> _pad;
    CGMaterialFX() : texturesloaded(0)
    {
    }
    virtual ~CGMaterialFX() {}
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void GetDamageDecalTextures(unsigned int, const ::NRadEngine::SGTexture * &, const ::NRadEngine::SGTexture * &) const;
    const ::NRadEngine::SGTexture * GetScorchDecalTexture(unsigned int);
    const ::NRadEngine::CSymbol64 & BallisticsCategory() const;
    const ::NRadEngine::CGMaterialFX::SDamage & BulletHitEffect() const;
    unsigned __int64 BulletHitArraySize() const;
    const ::NRadEngine::CGMaterialFX::SDamage & ShotgunHitEffect() const;
    unsigned __int64 ShotgunHitArraySize() const;
    const ::NRadEngine::SGTexture * LargeScorchMap() const;
    unsigned __int64 LargeScorchArraySize() const;
    const ::NRadEngine::SGTexture * SmallScorchMap() const;
    unsigned __int64 SmallScorchArraySize() const;
    const ::NRadEngine::SGTexture * ThermiteCloudScorchMap() const;
    unsigned __int64 ThermiteCloudScorchArraySize() const;
    const ::NRadEngine::SGTexture * TripleBarrelScorchMap() const;
    unsigned __int64 TripleBarrelScorchArraySize() const;
    const ::NRadEngine::CGMaterialFXData & Data() const;
    const ::NRadEngine::CGMaterialFXResource * Resource() const;
};
}
static_assert(sizeof(::NRadEngine::CGMaterialFX) == 224, "sizeof NRadEngine::CGMaterialFX");
static_assert(offsetof(::NRadEngine::CGMaterialFX, bullethit) == 24, "offsetof NRadEngine::CGMaterialFX::bullethit");
static_assert(offsetof(::NRadEngine::CGMaterialFX, shotgunhit) == 72, "offsetof NRadEngine::CGMaterialFX::shotgunhit");
static_assert(offsetof(::NRadEngine::CGMaterialFX, largescorch) == 120, "offsetof NRadEngine::CGMaterialFX::largescorch");
static_assert(offsetof(::NRadEngine::CGMaterialFX, smallscorch) == 144, "offsetof NRadEngine::CGMaterialFX::smallscorch");
static_assert(offsetof(::NRadEngine::CGMaterialFX, thermitecloudscorch) == 168, "offsetof NRadEngine::CGMaterialFX::thermitecloudscorch");
static_assert(offsetof(::NRadEngine::CGMaterialFX, triplebarrelscorch) == 192, "offsetof NRadEngine::CGMaterialFX::triplebarrelscorch");
static_assert(offsetof(::NRadEngine::CGMaterialFX, texturesloaded) == 216, "offsetof NRadEngine::CGMaterialFX::texturesloaded");
static_assert(offsetof(::NRadEngine::CGMaterialFX, _pad) == 220, "offsetof NRadEngine::CGMaterialFX::_pad");
static_assert(sizeof(::NRadEngine::CGMaterialFX::SDamage) == 48, "sizeof NRadEngine::CGMaterialFX::SDamage");
static_assert(offsetof(::NRadEngine::CGMaterialFX::SDamage, heightmap) == 0, "offsetof NRadEngine::CGMaterialFX::SDamage::heightmap");
static_assert(offsetof(::NRadEngine::CGMaterialFX::SDamage, layerblendmap) == 24, "offsetof NRadEngine::CGMaterialFX::SDamage::layerblendmap");

namespace NRadEngine {
}

inline const ::NRadEngine::SGTexture * NRadEngine::CGMaterialFX::SDamage::HeightMap() const { return heightmap.Texture(); }

namespace NRadEngine {
}

namespace NRadEngine {
inline const CGMaterialFXResource *CGMaterialFX::Resource() const { return (const CGMaterialFXResource *)resource; }
}
