#include "gs/cgstagingtexture.h"
#include "gs/cgsurfacemanager.h"
#include "essentials/cmemory.h"
#include "gs/gstypes_win7.h"
#include "engine/libs/gs/cgrawinterface.h"
namespace NRadEngine {
void CGStagingTexture::Initialize(unsigned __int64 ringcount_, unsigned __int64 width, unsigned __int64 height,
    ETextureFormat format, CAllocator& allocator)
{
    textures.Init(ringcount_, 0, CMemoryContext::CurrentPtr());
    textures.SetUsed(ringcount_);
    ringcount = ringcount_;
    for (unsigned __int64 i = 0; i < ringcount; ++i) {
        CMemory::Construct<SGTextureBuffer>(&textures[i]);
        CGSurfaceManager::CreateStagingTexture(textures[i], width, height, format, allocator);
    }
}
}

namespace NRadEngine {
void CGStagingTexture::Lock(void *&data, unsigned __int64 &stageidx_, unsigned int &pitch)
{
    stageidx_ = idx;
    data = CGSurfaceManager::Lock(textures[idx], pitch);
    ++idx;
    if (idx == ringcount)
        idx = 0;
}
}

namespace NRadEngine {
void CGStagingTexture::Unlock(unsigned __int64 idx_)
{
    CGSurfaceManager::Unlock(textures[idx_]);
}
}

namespace NRadEngine {
void CGStagingTexture::GPUCopyStageTexture(CGSComputeContext &context, unsigned __int64 fromstageidx, SGTextureData &totexture, unsigned __int64 texturearrayidx)
{
    CGRawInterface::CopyTextureSubresource(context, textures[fromstageidx], totexture, 0, 0, texturearrayidx, 0);
}
}

namespace NRadEngine {
void CGStagingTexture::Shutdown() {
    for (unsigned __int64 i = 0; i < ringcount; ++i) {
        CGSurfaceManager::DestroyStagingTexture(textures[i]);
        CMemory::Destruct(&textures[i]);
    }
    textures.Reset(0);
    ringcount = 0;
}
}
