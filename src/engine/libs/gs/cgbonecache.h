#pragma once
#include "engine/libs/numerics/c4vector.h"

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CGBufferedMemHandle; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine {
class CGBoneCache {
public:
    ::NRadEngine::CGBufferedMemHandle * currhandle;
    ::NRadEngine::CGBufferedMemHandle * prevhandle;
    ::NRadEngine::CGBufferedMemHandle * vechandle;
    ::NRadEngine::CTable<::NRadEngine::C4Vector> prevbones;
    unsigned __int64 numbones;
    CGBoneCache()
        : currhandle(0), prevhandle(0), vechandle(0),
          prevbones(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
    ~CGBoneCache() {  }
    void Initialize(unsigned int);
    void Shutdown();
    unsigned int Initialized() const;
    void Update(const ::NRadEngine::C4Vector * __restrict, const ::NRadEngine::C3Vector * __restrict);
    void Reset();
    const ::NRadEngine::SGBufferInput * BoneBuffer() const;
    const ::NRadEngine::SGBufferInput * BoneBufferPrev() const;
    const ::NRadEngine::SGBufferInput * BoneBufferVect() const;
};
}
static_assert(sizeof(::NRadEngine::CGBoneCache) == 88, "sizeof NRadEngine::CGBoneCache");
static_assert(offsetof(::NRadEngine::CGBoneCache, currhandle) == 0, "offsetof NRadEngine::CGBoneCache::currhandle");
static_assert(offsetof(::NRadEngine::CGBoneCache, prevhandle) == 8, "offsetof NRadEngine::CGBoneCache::prevhandle");
static_assert(offsetof(::NRadEngine::CGBoneCache, vechandle) == 16, "offsetof NRadEngine::CGBoneCache::vechandle");
static_assert(offsetof(::NRadEngine::CGBoneCache, prevbones) == 24, "offsetof NRadEngine::CGBoneCache::prevbones");
static_assert(offsetof(::NRadEngine::CGBoneCache, numbones) == 80, "offsetof NRadEngine::CGBoneCache::numbones");
namespace NRadEngine {

}
namespace NRadEngine {
}
namespace NRadEngine {
}

inline unsigned int NRadEngine::CGBoneCache::Initialized() const { return numbones > 0; }
