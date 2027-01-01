#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdrawdataset.h"
#include "engine/libs/gs/cgdynamicindexbuffer.h"
#include "engine/libs/gs/cgdynamicvertexbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgfog.h"
#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgskin.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGVertexBuffer; }
namespace NRadEngine { class CGIndexBuffer; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGFog; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { struct SGIrradianceTextures; }
namespace NRadEngine {
class CGEngineResources {
public:
    ::NRadEngine::CGMaterial airlight;
    ::NRadEngine::CGMaterial lightshaft;
    ::NRadEngine::CGMaterial volumelight;
    ::NRadEngine::CGDynamicVertexBuffer vertexbuffers[4];
    ::NRadEngine::CGDynamicIndexBuffer indexbuffers[4];
    float lightscales[4];
    ::NRadEngine::CGMaterial depthonlymaterial;
    ::NRadEngine::CGMaterial altfxmaterial;
    ::NRadEngine::CGMaterial prepassmaterial;
    ::NRadEngine::CGMaterial velocitymaterial;
    ::NRadEngine::CGMaterial outlinematerial;
    ::NRadEngine::CGTexture bokehtextures[8];
    ::NRadEngine::CGFog fog;
    ::NRadEngine::CGSkin skin;
    ::NRadEngine::SGTextureData default2dtexture;
    ::NRadEngine::SGTextureData default3dtexture;
    ::NRadEngine::SGTextureData default3dshadowtexture;
    ::NRadEngine::CGBuffer randombuffer;
    ::NRadEngine::SGTextureData randomtexture;
    ::NRadEngine::SGTextureData defaultambientspec;
    ::NRadEngine::CGBuffer defaultprobebox;
    ::NRadEngine::SGTextureData defaultgimap;
    ::NRadEngine::SGTextureData defaultao0map;
    ::NRadEngine::SGTextureData defaultao1map;
    ::NRadEngine::SGTextureData defaultbakedshadowmap;
    ::NRadEngine::SGTextureData defaultpunctualshadowmap;
    ::NRadEngine::SGIrradianceTextures defaultirradiance;
    ::NRadEngine::CGBuffer defaultirradiancecb;
    ::NRadEngine::CGTexture irislightmap;
    ::NRadEngine::CGTexture ditherpatterntexture;
    ::NRadEngine::SGProbeResources proberesources;
    ::NRadEngine::SGLightMapTextures defaultlightmaps;
    ::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> coneverts;
    ::NRadEngine::CSimpleTable<unsigned short> coneindices;
    ::NRadEngine::CSimpleTable<unsigned short> quadindices;
    ::NRadEngine::CGDynamicVertexBuffer fstrianglevb;
    ::NRadEngine::CGDynamicIndexBuffer fstriangleib;
    ::NRadEngine::CGDynamicVertexBuffer fsquadvb;
    ::NRadEngine::CGDynamicIndexBuffer fsquadib;
    ::NRadEngine::CGBuffer multiresmaskib;
    ::NRadEngine::CGBuffer multiresinnermaskib;
    int Initialize();
    int Shutdown();
    const ::NRadEngine::CGMaterial & GetAirLightMaterial() const;
    ::NRadEngine::CGMaterial & GetAirLightMaterial();
    const ::NRadEngine::CGMaterial & GetLightShaftMaterial() const;
    ::NRadEngine::CGMaterial & GetLightShaftMaterial();
    const ::NRadEngine::CGMaterial & GetVolumeLightMaterial() const;
    ::NRadEngine::CGMaterial & GetVolumeLightMaterial();
    const ::NRadEngine::CGVertexBuffer & GetLightVertexBuffer(unsigned int) const;
    ::NRadEngine::CGVertexBuffer & GetLightVertexBuffer(unsigned int);
    const ::NRadEngine::CGIndexBuffer & GetLightIndexBuffer(unsigned int) const;
    ::NRadEngine::CGIndexBuffer & GetLightIndexBuffer(unsigned int);
    float GetLightMeshScale(unsigned int) const;
    const ::NRadEngine::CGMaterial & DepthOnlyMaterial() const;
    ::NRadEngine::CGMaterial & DepthOnlyMaterial();
    const ::NRadEngine::CGMaterial & GetAltFXMaterial() const;
    ::NRadEngine::CGMaterial & GetAltFXMaterial();
    const ::NRadEngine::CGMaterial & PrepassMaterial() const;
    const ::NRadEngine::CGMaterial & VelocityMaterial() const;
    const ::NRadEngine::CGMaterial & OutlineMaterial() const;
    const ::NRadEngine::CGTexture & BokehTexture(unsigned __int64) const;
    ::NRadEngine::CGTexture & BokehTexture(unsigned __int64);
    const ::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> & GetConeVertices() const;
    const ::NRadEngine::CSimpleTable<unsigned short> & GetQuadIndices() const;
    const ::NRadEngine::SGTexture & GetDiffuseScatterMap() const;
    const ::NRadEngine::SGTexture & Default2DTexture() const;
    const ::NRadEngine::SGTexture & GetDefault3DTexture() const;
    const ::NRadEngine::SGTexture & GetDefault3DShadowTexture() const;
    const ::NRadEngine::CGBuffer & GetRandomValuesBuffer() const;
    const ::NRadEngine::SGTexture & GetRandomValuesTexture() const;
    ::NRadEngine::CGFog & Fog();
    const ::NRadEngine::CGFog & Fog() const;
    const ::NRadEngine::SGProbeResources * DefaultProbeResources() const;
    const ::NRadEngine::SGTexture & DefaultGILightMap() const;
    const ::NRadEngine::SGTexture & DefaultAO0LightMap() const;
    const ::NRadEngine::SGTexture & DefaultAO1LightMap() const;
    const ::NRadEngine::SGTexture & DefaultBakedShadowMap() const;
    const ::NRadEngine::SGTexture & DefaultPunctualShadowMap() const;
    const ::NRadEngine::SGLightMapTextures * DefaultLightMaps() const;
    const ::NRadEngine::SGIrradianceTextures * DefaultIrradiance() const;
    const ::NRadEngine::CGBuffer & DefaultIrradianceCB() const;
    const ::NRadEngine::CGVertexBuffer & FSTriangleVB() const;
    const ::NRadEngine::CGIndexBuffer & FSTriangleIB() const;
    const ::NRadEngine::CGVertexBuffer & FSQuadVB() const;
    const ::NRadEngine::CGIndexBuffer & FSQuadIB() const;
    const ::NRadEngine::CGBuffer & MultiResMaskIB() const;
    const ::NRadEngine::CGBuffer & MultiResInnerMaskIB() const;
};
}
static_assert(sizeof(::NRadEngine::CGEngineResources) == 5072, "sizeof NRadEngine::CGEngineResources");
static_assert(offsetof(::NRadEngine::CGEngineResources, airlight) == 0, "offsetof NRadEngine::CGEngineResources::airlight");
static_assert(offsetof(::NRadEngine::CGEngineResources, lightshaft) == 144, "offsetof NRadEngine::CGEngineResources::lightshaft");
static_assert(offsetof(::NRadEngine::CGEngineResources, volumelight) == 288, "offsetof NRadEngine::CGEngineResources::volumelight");
static_assert(offsetof(::NRadEngine::CGEngineResources, vertexbuffers) == 432, "offsetof NRadEngine::CGEngineResources::vertexbuffers");
static_assert(offsetof(::NRadEngine::CGEngineResources, indexbuffers) == 2128, "offsetof NRadEngine::CGEngineResources::indexbuffers");
static_assert(offsetof(::NRadEngine::CGEngineResources, lightscales) == 2416, "offsetof NRadEngine::CGEngineResources::lightscales");
static_assert(offsetof(::NRadEngine::CGEngineResources, depthonlymaterial) == 2432, "offsetof NRadEngine::CGEngineResources::depthonlymaterial");
static_assert(offsetof(::NRadEngine::CGEngineResources, altfxmaterial) == 2576, "offsetof NRadEngine::CGEngineResources::altfxmaterial");
static_assert(offsetof(::NRadEngine::CGEngineResources, prepassmaterial) == 2720, "offsetof NRadEngine::CGEngineResources::prepassmaterial");
static_assert(offsetof(::NRadEngine::CGEngineResources, velocitymaterial) == 2864, "offsetof NRadEngine::CGEngineResources::velocitymaterial");
static_assert(offsetof(::NRadEngine::CGEngineResources, outlinematerial) == 3008, "offsetof NRadEngine::CGEngineResources::outlinematerial");
static_assert(offsetof(::NRadEngine::CGEngineResources, bokehtextures) == 3152, "offsetof NRadEngine::CGEngineResources::bokehtextures");
static_assert(offsetof(::NRadEngine::CGEngineResources, fog) == 3344, "offsetof NRadEngine::CGEngineResources::fog");
static_assert(offsetof(::NRadEngine::CGEngineResources, skin) == 3440, "offsetof NRadEngine::CGEngineResources::skin");
static_assert(offsetof(::NRadEngine::CGEngineResources, default2dtexture) == 3464, "offsetof NRadEngine::CGEngineResources::default2dtexture");
static_assert(offsetof(::NRadEngine::CGEngineResources, default3dtexture) == 3472, "offsetof NRadEngine::CGEngineResources::default3dtexture");
static_assert(offsetof(::NRadEngine::CGEngineResources, default3dshadowtexture) == 3480, "offsetof NRadEngine::CGEngineResources::default3dshadowtexture");
static_assert(offsetof(::NRadEngine::CGEngineResources, randombuffer) == 3488, "offsetof NRadEngine::CGEngineResources::randombuffer");
static_assert(offsetof(::NRadEngine::CGEngineResources, randomtexture) == 3536, "offsetof NRadEngine::CGEngineResources::randomtexture");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultambientspec) == 3544, "offsetof NRadEngine::CGEngineResources::defaultambientspec");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultprobebox) == 3552, "offsetof NRadEngine::CGEngineResources::defaultprobebox");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultgimap) == 3600, "offsetof NRadEngine::CGEngineResources::defaultgimap");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultao0map) == 3608, "offsetof NRadEngine::CGEngineResources::defaultao0map");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultao1map) == 3616, "offsetof NRadEngine::CGEngineResources::defaultao1map");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultbakedshadowmap) == 3624, "offsetof NRadEngine::CGEngineResources::defaultbakedshadowmap");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultpunctualshadowmap) == 3632, "offsetof NRadEngine::CGEngineResources::defaultpunctualshadowmap");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultirradiance) == 3640, "offsetof NRadEngine::CGEngineResources::defaultirradiance");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultirradiancecb) == 3736, "offsetof NRadEngine::CGEngineResources::defaultirradiancecb");
static_assert(offsetof(::NRadEngine::CGEngineResources, irislightmap) == 3784, "offsetof NRadEngine::CGEngineResources::irislightmap");
static_assert(offsetof(::NRadEngine::CGEngineResources, ditherpatterntexture) == 3808, "offsetof NRadEngine::CGEngineResources::ditherpatterntexture");
static_assert(offsetof(::NRadEngine::CGEngineResources, proberesources) == 3832, "offsetof NRadEngine::CGEngineResources::proberesources");
static_assert(offsetof(::NRadEngine::CGEngineResources, defaultlightmaps) == 3848, "offsetof NRadEngine::CGEngineResources::defaultlightmaps");
static_assert(offsetof(::NRadEngine::CGEngineResources, coneverts) == 3888, "offsetof NRadEngine::CGEngineResources::coneverts");
static_assert(offsetof(::NRadEngine::CGEngineResources, coneindices) == 3920, "offsetof NRadEngine::CGEngineResources::coneindices");
static_assert(offsetof(::NRadEngine::CGEngineResources, quadindices) == 3952, "offsetof NRadEngine::CGEngineResources::quadindices");
static_assert(offsetof(::NRadEngine::CGEngineResources, fstrianglevb) == 3984, "offsetof NRadEngine::CGEngineResources::fstrianglevb");
static_assert(offsetof(::NRadEngine::CGEngineResources, fstriangleib) == 4408, "offsetof NRadEngine::CGEngineResources::fstriangleib");
static_assert(offsetof(::NRadEngine::CGEngineResources, fsquadvb) == 4480, "offsetof NRadEngine::CGEngineResources::fsquadvb");
static_assert(offsetof(::NRadEngine::CGEngineResources, fsquadib) == 4904, "offsetof NRadEngine::CGEngineResources::fsquadib");
static_assert(offsetof(::NRadEngine::CGEngineResources, multiresmaskib) == 4976, "offsetof NRadEngine::CGEngineResources::multiresmaskib");
static_assert(offsetof(::NRadEngine::CGEngineResources, multiresinnermaskib) == 5024, "offsetof NRadEngine::CGEngineResources::multiresinnermaskib");

namespace NRadEngine {
inline const CGTexture &CGEngineResources::BokehTexture(unsigned __int64 idx) const { return bokehtextures[idx]; }
}

namespace NRadEngine {
inline const SGProbeResources *CGEngineResources::DefaultProbeResources() const { return &proberesources; }
}

inline const ::NRadEngine::CGBuffer & NRadEngine::CGEngineResources::MultiResMaskIB() const { return multiresmaskib; }

inline const ::NRadEngine::SGTexture & NRadEngine::CGEngineResources::Default2DTexture() const { return default2dtexture.Texture(); }

inline const ::NRadEngine::SGTexture & NRadEngine::CGEngineResources::GetDefault3DTexture() const { return default3dtexture.Texture(); }

namespace NRadEngine {
inline const SGTexture &CGEngineResources::GetDiffuseScatterMap() const { return skin.DiffuseScatterMap(); }
inline const CGFog &CGEngineResources::Fog() const { return fog; }
}

namespace NRadEngine {
inline const CGMaterial &CGEngineResources::GetVolumeLightMaterial() const { return volumelight; }
inline const CGVertexBuffer &CGEngineResources::GetLightVertexBuffer(unsigned int type) const { return vertexbuffers[type].VB(); }
inline const CGIndexBuffer &CGEngineResources::GetLightIndexBuffer(unsigned int type) const { return indexbuffers[type].IB(); }
inline const CSimpleTable<unsigned short> &CGEngineResources::GetQuadIndices() const { return quadindices; }
}

namespace NRadEngine {
inline const CGMaterial &CGEngineResources::DepthOnlyMaterial() const { return depthonlymaterial; }
inline const CGMaterial &CGEngineResources::GetAltFXMaterial() const { return altfxmaterial; }
inline const CGMaterial &CGEngineResources::PrepassMaterial() const { return prepassmaterial; }
inline const CGMaterial &CGEngineResources::VelocityMaterial() const { return velocitymaterial; }
inline const CGMaterial &CGEngineResources::OutlineMaterial() const { return outlinematerial; }
}

inline const ::NRadEngine::SGIrradianceTextures * NRadEngine::CGEngineResources::DefaultIrradiance() const { return &defaultirradiance; }
inline const ::NRadEngine::CGBuffer & NRadEngine::CGEngineResources::MultiResInnerMaskIB() const { return multiresinnermaskib; }

namespace NRadEngine {
inline float CGEngineResources::GetLightMeshScale(unsigned int type) const { return lightscales[type]; }
inline const CGMaterial &CGEngineResources::GetLightShaftMaterial() const { return lightshaft; }
inline CGMaterial &CGEngineResources::GetLightShaftMaterial() { return lightshaft; }
}

#include "engine/libs/gs/cgdynamicindexbuffer.h"
#include "engine/libs/gs/cgdynamicvertexbuffer.h"
namespace NRadEngine {
inline const CGVertexBuffer &CGEngineResources::FSTriangleVB() const { return fstrianglevb.VB(); }
inline const CGIndexBuffer &CGEngineResources::FSTriangleIB() const { return fstriangleib.IB(); }
inline const CGVertexBuffer &CGEngineResources::FSQuadVB() const { return fsquadvb.VB(); }
inline const CGIndexBuffer &CGEngineResources::FSQuadIB() const { return fsquadib.IB(); }
}

namespace NRadEngine {
inline const CGMaterial &CGEngineResources::GetAirLightMaterial() const { return airlight; }
inline CGMaterial &CGEngineResources::GetAirLightMaterial() { return airlight; }
inline CGVertexBuffer &CGEngineResources::GetLightVertexBuffer(unsigned int type) { return vertexbuffers[type].VB(); }
inline CGIndexBuffer &CGEngineResources::GetLightIndexBuffer(unsigned int type) { return indexbuffers[type].IB(); }
}

#include "engine/libs/gs/gstypes_win7.h"
namespace NRadEngine {
inline const SGTexture &CGEngineResources::DefaultGILightMap() const { return defaultgimap.texture; }
inline const SGTexture &CGEngineResources::DefaultAO0LightMap() const { return defaultao0map.texture; }
inline const SGTexture &CGEngineResources::DefaultAO1LightMap() const { return defaultao1map.texture; }
inline const SGTexture &CGEngineResources::DefaultBakedShadowMap() const { return defaultbakedshadowmap.texture; }
inline const SGTexture &CGEngineResources::DefaultPunctualShadowMap() const { return defaultpunctualshadowmap.texture; }
}

namespace NRadEngine {
inline const SGLightMapTextures *CGEngineResources::DefaultLightMaps() const { return &defaultlightmaps; }
inline const CGBuffer &CGEngineResources::DefaultIrradianceCB() const { return defaultirradiancecb; }
}
