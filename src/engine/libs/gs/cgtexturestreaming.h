#pragma once

#include <stddef.h>
namespace NRadEngine { class CGTextureStreamingResource; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
class CGTextureStreaming {
public:
    const ::NRadEngine::CGTextureStreamingResource * resource = nullptr;
    unsigned int handle = 0xffffffff;
    float objpreloaddist = 0.0f;
    unsigned int objectsystem = 0;
    unsigned int padding = 0;
    int Initialize(const ::NRadEngine::CGTextureStreamingResource *, unsigned __int64, float);
    int Shutdown();
    void AddSamplePosition(const ::NRadEngine::C3Vector &, const ::NRadEngine::CSphere &) const;
    void ResetSamplePositions() const;
};
}
static_assert(sizeof(::NRadEngine::CGTextureStreaming) == 24, "sizeof NRadEngine::CGTextureStreaming");
static_assert(offsetof(::NRadEngine::CGTextureStreaming, resource) == 0, "offsetof NRadEngine::CGTextureStreaming::resource");
static_assert(offsetof(::NRadEngine::CGTextureStreaming, handle) == 8, "offsetof NRadEngine::CGTextureStreaming::handle");
static_assert(offsetof(::NRadEngine::CGTextureStreaming, objpreloaddist) == 12, "offsetof NRadEngine::CGTextureStreaming::objpreloaddist");
static_assert(offsetof(::NRadEngine::CGTextureStreaming, objectsystem) == 16, "offsetof NRadEngine::CGTextureStreaming::objectsystem");
static_assert(offsetof(::NRadEngine::CGTextureStreaming, padding) == 20, "offsetof NRadEngine::CGTextureStreaming::padding");
