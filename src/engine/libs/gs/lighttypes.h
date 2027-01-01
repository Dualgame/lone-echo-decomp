#pragma once

namespace NRadEngine {
enum EAreaLightType : int { eSphericalLight = 0, eQuadLight = 1, eDiskLight = 2, kNumAreaLightTypes = 3 };
}
namespace NRadEngine {
enum ELightType : int { ePointLight = 0, eSpotLight = 1, kNumClusteredLightTypes = 2, eDirectionalLight = 2, kNumLightTypes = 3 };
}
namespace NRadEngine {
enum ELightTypeExt : int { eVolumeLight = 3, kNumLightTypesExt = 4 };
}
namespace NRadEngine {
enum ELightAttenuation : int { eNoLightAttenuation = 0, eLinearLightAttenuation = 1, eQuadraticLightAttenuation = 2, eCubicLightAttenuation = 3 };
}
namespace NRadEngine {
enum ELightOptions : int { eEnableDiffuse = 1, eEnableSpecular = 2, eCastShadows = 4, eCastLevelShadows = 8, eCastActorShadows = 16, eLightTransparents = 32, eLightOpaques = 64, eLightParticles = 128, eLightEnabled = 256, eUseLightShaft = 512, eUseLightShaftShadows = 1024, eUseFog = 2048, eBakeDirect = 4096, eBakeIndirect = 8192, eUseNonUniformFog = 16384, eCastOpaqueShadows = 32768, eCastAlphaTestShadows = 65536, eCastTransparentShadows = 131072, eBakeOnlyIrradiance = 262144, eDontBakeIrradiance = 524288, ePrimaryDirLight = 1048576, eEyesOnlyLight = 2097152, eBakeShadow = 4194304, eLightVolumetrics = 8388608, eCastAllLevelShadows = 16777216 };
}
namespace NRadEngine {
enum EShadowDrawFlags : int { eDrawOpaqueShadows = 1, eDrawAlphaTestShadows = 2, eDrawTransparentShadows = 4 };
}
namespace NRadEngine {
enum ELightQualityLevel : unsigned int { eLightQualityLow = 1, eLightQualityMedium = 2, eLightQualityHi = 4, kNumLightQualityLevels = 3, eLightQualityAll = 7 };
}
namespace NRadEngine {
inline unsigned int GetShadowDirLightMask(unsigned int mask) { return (mask & 0x80) && mask != 0xffffffff ? 0 : mask; }
}
