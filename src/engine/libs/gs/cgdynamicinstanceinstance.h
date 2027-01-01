#pragma once
#include "gs/cgmaterial.h"
#include "gs/cgshadersetresource.h"

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/cglightmapresource.h"
#include "engine/libs/gs/cglightmaps.h"
#include "engine/libs/gs/cgtexturestreaming.h"
#include "engine/libs/gs/cgtexturestreamingresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGDynamicInstanceResource; }
namespace NRadEngine { class CGLightMapResource; }
namespace NRadEngine { class CGLightMaps; }
namespace NRadEngine { class CGTextureStreaming; }
namespace NRadEngine {
class CGDynamicInstanceInstance : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> materials;
    ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> shadersets;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGLightMapResource> lightmapresource;
    ::NRadEngine::CGLightMaps lightmaps;
    ::NRadEngine::CGTextureStreaming texstreaming;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGTextureStreamingResource> tsresource;
    unsigned __int64 maxstreamingsamples;
    CGDynamicInstanceInstance() : maxstreamingsamples(0) {}
    virtual ~CGDynamicInstanceInstance() {}
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    ::NRadEngine::CGDynamicInstanceResource * Resource();
    const ::NRadEngine::CGDynamicInstanceResource * Resource() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> & Materials() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> & ShaderSets() const;
    const ::NRadEngine::CResourceInstanceT<::NRadEngine::CGLightMapResource> & LightMapResource() const;
    const ::NRadEngine::CGLightMaps & LightMaps() const;
    unsigned int HasLightMaps() const;
    const ::NRadEngine::CGTextureStreaming & TextureStreaming() const;
    void SetMaxTexStreamingSamples(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGDynamicInstanceInstance) == 288, "sizeof NRadEngine::CGDynamicInstanceInstance");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, materials) == 24, "offsetof NRadEngine::CGDynamicInstanceInstance::materials");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, shadersets) == 80, "offsetof NRadEngine::CGDynamicInstanceInstance::shadersets");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, lightmapresource) == 136, "offsetof NRadEngine::CGDynamicInstanceInstance::lightmapresource");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, lightmaps) == 160, "offsetof NRadEngine::CGDynamicInstanceInstance::lightmaps");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, texstreaming) == 232, "offsetof NRadEngine::CGDynamicInstanceInstance::texstreaming");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, tsresource) == 256, "offsetof NRadEngine::CGDynamicInstanceInstance::tsresource");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceInstance, maxstreamingsamples) == 280, "offsetof NRadEngine::CGDynamicInstanceInstance::maxstreamingsamples");

namespace NRadEngine {
}

#include "engine/libs/gs/cgdynamicinstanceresource.h"
namespace NRadEngine {
inline CGDynamicInstanceResource *CGDynamicInstanceInstance::Resource() { return prcast_<CGDynamicInstanceResource>(resource); }
inline const CGDynamicInstanceResource *CGDynamicInstanceInstance::Resource() const { return prcast_<const CGDynamicInstanceResource>(resource); }
}

namespace NRadEngine {
inline const CTableXT<CGMaterial> &CGDynamicInstanceInstance::Materials() const { return materials; }
inline const CTableXT<CGShaderSetInstance> &CGDynamicInstanceInstance::ShaderSets() const { return shadersets; }
inline const CGLightMaps &CGDynamicInstanceInstance::LightMaps() const { return lightmaps; }
inline const CGTextureStreaming &CGDynamicInstanceInstance::TextureStreaming() const { return texstreaming; }
inline void CGDynamicInstanceInstance::SetMaxTexStreamingSamples(unsigned __int64 samples) { maxstreamingsamples = samples; }
}

namespace NRadEngine {
}
