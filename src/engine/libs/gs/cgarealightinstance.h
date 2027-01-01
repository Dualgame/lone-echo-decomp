#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/gs/cgarealight.h"
#include <stddef.h>
namespace NRadEngine { struct SGAreaLightParams; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CGAreaLightInstance {
public:
    ::NRadEngine::SGAreaLightParams light;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    CGAreaLightInstance();
    ~CGAreaLightInstance();
    int Initialize(const ::NRadEngine::SGAreaLightParams &);
    int Shutdown();
    void Render(::NRadEngine::CGRenderer &);
    void Update(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &);
    void Update(float);
    const ::NRadEngine::SGAreaLightParams & Light() const;
    ::NRadEngine::SGAreaLightParams & Light();
    void SetLightSelected(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGAreaLightInstance) == 100, "sizeof NRadEngine::CGAreaLightInstance");
static_assert(offsetof(::NRadEngine::CGAreaLightInstance, light) == 0, "offsetof NRadEngine::CGAreaLightInstance::light");
static_assert(offsetof(::NRadEngine::CGAreaLightInstance, flags) == 96, "offsetof NRadEngine::CGAreaLightInstance::flags");
