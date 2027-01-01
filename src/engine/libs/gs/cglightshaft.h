#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgtexture.h"
#include <stddef.h>
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { struct SGLightShaftUniforms; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine {
class CGLightShaft {
public:
    ::NRadEngine::CGDrawData draws[4];
    ::NRadEngine::CGLight * sptlight;
    ::NRadEngine::CGTexture gobo;
    unsigned __int64 goboslots[4];
    float meshscale;
    ::NRadEngine::SPad<4> padding;
protected:
    void AddDrawData(::NRadEngine::CGRenderCollector &, unsigned int, unsigned int, const ::NRadEngine::SGLightShaftUniforms &, unsigned int);
public:
    CGLightShaft();
    ~CGLightShaft();
    int Initialize(::NRadEngine::CGLight &);
    int Shutdown();
    void Update(float);
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, unsigned int, const ::NRadEngine::C44Matrix &, float, const ::NRadEngine::C44Matrix &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGLightShaft) == 2664, "sizeof NRadEngine::CGLightShaft");
static_assert(offsetof(::NRadEngine::CGLightShaft, draws) == 0, "offsetof NRadEngine::CGLightShaft::draws");
static_assert(offsetof(::NRadEngine::CGLightShaft, sptlight) == 2592, "offsetof NRadEngine::CGLightShaft::sptlight");
static_assert(offsetof(::NRadEngine::CGLightShaft, gobo) == 2600, "offsetof NRadEngine::CGLightShaft::gobo");
static_assert(offsetof(::NRadEngine::CGLightShaft, goboslots) == 2624, "offsetof NRadEngine::CGLightShaft::goboslots");
static_assert(offsetof(::NRadEngine::CGLightShaft, meshscale) == 2656, "offsetof NRadEngine::CGLightShaft::meshscale");
static_assert(offsetof(::NRadEngine::CGLightShaft, padding) == 2660, "offsetof NRadEngine::CGLightShaft::padding");
