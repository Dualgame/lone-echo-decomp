#pragma once

#include "engine/libs/gs/cgdrawdata.h"
#include <stddef.h>
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine {
class CGAirLight {
public:
    ::NRadEngine::CGDrawData draws[2];
    ::NRadEngine::CGLight * light;
    float meshscale;
    unsigned int initialized;
    CGAirLight();
    ~CGAirLight();
    int Initialize(::NRadEngine::CGLight &);
    unsigned int IsInitialized() const;
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, const ::NRadEngine::C44Matrix &, unsigned int);
    void Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CGAirLight) == 1312, "sizeof NRadEngine::CGAirLight");
static_assert(offsetof(::NRadEngine::CGAirLight, draws) == 0, "offsetof NRadEngine::CGAirLight::draws");
static_assert(offsetof(::NRadEngine::CGAirLight, light) == 1296, "offsetof NRadEngine::CGAirLight::light");
static_assert(offsetof(::NRadEngine::CGAirLight, meshscale) == 1304, "offsetof NRadEngine::CGAirLight::meshscale");
static_assert(offsetof(::NRadEngine::CGAirLight, initialized) == 1308, "offsetof NRadEngine::CGAirLight::initialized");
