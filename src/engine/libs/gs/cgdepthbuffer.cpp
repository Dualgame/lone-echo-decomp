#include "gs/cgdepthbuffer.h"
#include "gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CGDepthBuffer::Cleanup(unsigned int cleanupdescriptors) {
    width = 0;
    height = 0;
    SGBufferInput htile;
    CGSurfaceManager::DestroyDepthBuffer(depth, readonlydepth, htile, cleanupdescriptors);
    CGSurfaceManager::DestroyTexture(texture, 0, cleanupdescriptors);
    CGSurfaceManager::DestroyTexture(stenciltexture, 0, cleanupdescriptors);
    CGSurfaceManager::DestroyRenderTarget(rt);
    for (unsigned __int64 i = 0; i < 16; ++i) {
        CGSurfaceManager::DestroyDepthBuffer(deptharrayslices[i]);
        CGSurfaceManager::DestroyTexture(texarrayslices[i], 0, cleanupdescriptors);
        CGSurfaceManager::DestroyRenderTarget(rtslices[i]);
    }
    memsize = 0;
}
}

namespace NRadEngine {
CGDepthBuffer::CGDepthBuffer() : shadowbuffer(0), usehtile(0), decompresscopy(0) {
}
}

namespace NRadEngine {
NRadEngine::CGDepthBuffer::~CGDepthBuffer() {}
}
#include "gs/cgsurfacemanager.h"
namespace NRadEngine {
int CGDepthBuffer::Initialize(ETextureFormat fmt_, unsigned __int64 nwidth, unsigned __int64 nheight, unsigned __int64 arraysize_,
                              unsigned int shadowbuffer_, unsigned int usehtile_, unsigned int decompresscopy_, EMSAAMode msaamode_,
                              SGRTAllocator &allocator_, CSymbol64 name_) {
    shadowbuffer = shadowbuffer_;
    usehtile = (unsigned short)usehtile_;
    decompresscopy = (unsigned short)decompresscopy_;
    allocator = allocator_;
    RAD_ASSERT(arraysize_ <= kMaxRTArraySize && arraysize_ != 0);
    width = CMath::Max<unsigned __int64>(nwidth, 1);
    height = CMath::Max<unsigned __int64>(nheight, 1);
    format = fmt_;
    name = name_;
    msaamode = msaamode_;
    textureoutput = SGTextureOutput();
    autogenmips = 0;
    arraysize = arraysize_;
    SGBufferInput htilebuffer;
    depth = CGSurfaceManager::CreateDepthBuffer(width, height, arraysize, texture, stenciltexture, htilebuffer, readonlydepth, memsize,
                                                format, 1, shadowbuffer, usehtile, decompresscopy, msaamode, allocator, name.String());
    rt = CGSurfaceManager::CreateRenderTargetFromDepthTarget(depth);
    if (arraysize > 1) {
        CGSurfaceManager::CreateDepthBufferArraySlices(depth, deptharrayslices, name.String());
        CGSurfaceManager::CreateTexture2DArraySlices(texture, texarrayslices, 16, name.String());
        for (unsigned __int64 i = 0; i < arraysize; ++i)
            rtslices[i] = CGSurfaceManager::CreateRenderTargetFromDepthTarget(deptharrayslices[i]);
    }
    return 0;
}
}

namespace NRadEngine {
int CGDepthBuffer::Destroy()
{
    Cleanup(1);
    return 0;
}
}

namespace NRadEngine {
int CGDepthBuffer::BeforeResize()
{
    Cleanup(0);
    return 0;
}
}

namespace NRadEngine {
int CGDepthBuffer::Resize(unsigned __int64 nwidth, unsigned __int64 nheight, EMSAAMode msaamode_)
{
    width = nwidth;
    height = nheight;
    msaamode = msaamode_;
    return Initialize(format, nwidth, nheight, arraysize, shadowbuffer, usehtile, decompresscopy, msaamode_, allocator, name);
}
}
