#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CGVolumeHexahedronLight; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGVolumetricLightParams; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine { class CBox; }
namespace NRadEngine {
class CGVolumetricLightInstance {
public:
    ::NRadEngine::CGVolumeHexahedronLight * hexlight;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector camfadeposa;
    ::NRadEngine::C3Vector camfadeposb;
    float fadevalue;
    float fadespeed;
    float intensitymultiplier;
    ::NRadEngine::C3Vector baseprimarycolor;
    ::NRadEngine::SPad<4> _pad;
    CGVolumetricLightInstance();
    ~CGVolumetricLightInstance();
    int Initialize(::NRadEngine::CAllocator &, const ::NRadEngine::SGVolumetricLightParams &);
    int Shutdown(::NRadEngine::CAllocator &);
    void DebugRender(::NRadEngine::CGRenderCollector &);
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, unsigned int);
    void Update(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &, const ::NRadEngine::CActiveSceneSets *);
    void Update(float);
    void SetLightSelected(unsigned int);
    void StartFade(unsigned int, float);
    unsigned int CurrentlyEnabled();
    ::NRadEngine::CBox GetBoundingBox();
    const ::NRadEngine::CGVolumeHexahedronLight & GetVolumeLight() const;
    ::NRadEngine::CGVolumeHexahedronLight & GetVolumeLight();
    void SetPrimaryColor(const ::NRadEngine::C3Vector &);
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGVolumetricLightInstance) == 64, "sizeof NRadEngine::CGVolumetricLightInstance");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, hexlight) == 0, "offsetof NRadEngine::CGVolumetricLightInstance::hexlight");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, flags) == 8, "offsetof NRadEngine::CGVolumetricLightInstance::flags");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, camfadeposa) == 12, "offsetof NRadEngine::CGVolumetricLightInstance::camfadeposa");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, camfadeposb) == 24, "offsetof NRadEngine::CGVolumetricLightInstance::camfadeposb");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, fadevalue) == 36, "offsetof NRadEngine::CGVolumetricLightInstance::fadevalue");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, fadespeed) == 40, "offsetof NRadEngine::CGVolumetricLightInstance::fadespeed");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, intensitymultiplier) == 44, "offsetof NRadEngine::CGVolumetricLightInstance::intensitymultiplier");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, baseprimarycolor) == 48, "offsetof NRadEngine::CGVolumetricLightInstance::baseprimarycolor");
static_assert(offsetof(::NRadEngine::CGVolumetricLightInstance, _pad) == 60, "offsetof NRadEngine::CGVolumetricLightInstance::_pad");

inline ::NRadEngine::CGVolumeHexahedronLight & NRadEngine::CGVolumetricLightInstance::GetVolumeLight() { return *hexlight; }

#include "engine/libs/gs/cgvolumetriclight.h"
namespace NRadEngine {
inline void CGVolumetricLightInstance::SetPrimaryColor(const C3Vector &color)
{
    RAD_ASSERT(hexlight != 0);
    hexlight->SetPrimaryColor(color);
    baseprimarycolor = color;
}
}

inline unsigned int NRadEngine::CGVolumetricLightInstance::CurrentlyEnabled() { return flags.True(4); }
inline void NRadEngine::CGVolumetricLightInstance::SetEnabled(unsigned int a0) { flags.SetTo(32, a0); }
inline void NRadEngine::CGVolumetricLightInstance::SetLightSelected(unsigned int a0) { flags.SetTo(8, a0); }
