#pragma once

#include "engine/libs/gs/cgrawvertexbuffer.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGVertexBuffer; }
namespace NRadEngine {
class CGDynamicVBManager {
protected:
    static const unsigned __int64 kNumBuffers;
public:
    ::NRadEngine::CGRawVertexBuffer buffers[4];
    unsigned __int64 size;
    unsigned __int64 used;
    char *ptrs[4];
    char *shadowmem;
    unsigned __int64 currbuffer;
    CGDynamicVBManager()
        : size(0), used(0), ptrs(), shadowmem(0), currbuffer(0)
    {
    }
    void Initialize(unsigned __int64, ::NRadEngine::CAllocator &);
    void Shutdown();
    void *RequestVB(const ::NRadEngine::CGVertexFormat &, unsigned __int64, ::NRadEngine::CGVertexBuffer &, unsigned __int64);
    void Begin();
    void End();
};
}
static_assert(sizeof(::NRadEngine::CGDynamicVBManager) == 256, "sizeof NRadEngine::CGDynamicVBManager");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, buffers) == 0, "offsetof NRadEngine::CGDynamicVBManager::buffers");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, size) == 192, "offsetof NRadEngine::CGDynamicVBManager::size");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, used) == 200, "offsetof NRadEngine::CGDynamicVBManager::used");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, ptrs) == 208, "offsetof NRadEngine::CGDynamicVBManager::ptrs");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, shadowmem) == 240, "offsetof NRadEngine::CGDynamicVBManager::shadowmem");
static_assert(offsetof(::NRadEngine::CGDynamicVBManager, currbuffer) == 248, "offsetof NRadEngine::CGDynamicVBManager::currbuffer");

namespace NRadEngine {
}
