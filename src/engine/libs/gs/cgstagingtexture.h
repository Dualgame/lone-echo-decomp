#pragma once

#include "engine/libs/containers/csimpletable.h"
#include <stddef.h>
namespace NRadEngine { struct SGTextureBuffer; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine {
class CGStagingTexture {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::SGTextureBuffer> textures;
    unsigned __int64 ringcount;
    unsigned __int64 idx;
    CGStagingTexture() : ringcount(0), idx(0) {}
    void Initialize(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, ::NRadEngine::CAllocator &);
    void Lock(void *&, unsigned __int64 &, unsigned int &);
    void Unlock(unsigned __int64);
    void GPUCopyStageTexture(::NRadEngine::SGThreadContext &, unsigned __int64, ::NRadEngine::SGTextureData &, unsigned __int64);
    void GPUCopyStageTexture(::NRadEngine::CGSComputeContext &, unsigned __int64, ::NRadEngine::SGTextureData &, unsigned __int64);
    void Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CGStagingTexture) == 48, "sizeof NRadEngine::CGStagingTexture");
static_assert(offsetof(::NRadEngine::CGStagingTexture, textures) == 0, "offsetof NRadEngine::CGStagingTexture::textures");
static_assert(offsetof(::NRadEngine::CGStagingTexture, ringcount) == 32, "offsetof NRadEngine::CGStagingTexture::ringcount");
static_assert(offsetof(::NRadEngine::CGStagingTexture, idx) == 40, "offsetof NRadEngine::CGStagingTexture::idx");

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/gstypes_win7.h"
