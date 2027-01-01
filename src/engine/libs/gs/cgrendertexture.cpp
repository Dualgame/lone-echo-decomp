#include "gs/cgrendertexture.h"
#include "gs/gstypes.h"
#include "gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgresourcetracker.h"

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
static unsigned __int64 NumMipMaps(unsigned __int64 w, unsigned __int64 h)
{
    unsigned __int64 numlevels = 1;
    while (w > 1 || h > 1) {
        ++numlevels;
        w >>= 1;
        h >>= 1;
    }
    return numlevels;
}
}

#include "engine/libs/gs/cgrawinterface.h"
namespace NRadEngine {
}
namespace NRadEngine {
void CGRenderTexture::Cleanup(unsigned int flags) {
    width = 0;
    height = 0;
    depth = 0;
    CGSurfaceManager::DestroyTexture(texture, 1, flags);
    CGSurfaceManager::DestroyOutputTexture(textureoutput);
    CGSurfaceManager::DestroyTexture(resolvetexture, 1, flags);
    CGSurfaceManager::DestroyRenderTarget(resolvetarget);
    CGSurfaceManager::DestroyRenderTarget(srgbtarget);
    CGSurfaceManager::DestroyRenderTarget(rt);
    for (unsigned __int64 i = 0; i < arraysize; ++i) {
        CGSurfaceManager::DestroyRenderTarget(rtslices[i]);
        CGSurfaceManager::DestroyTexture(texarrayslices[i], 1, flags);
    }
    memsize = 0;
}
}
namespace NRadEngine {
}

namespace NRadEngine {
CGRenderTexture::CGRenderTexture() : createcomputetarget(0), autogenmips(0) {}
}
namespace NRadEngine {
}

namespace NRadEngine {
CGRenderTexture::~CGRenderTexture() {}
}
namespace NRadEngine {

int CGRenderTexture::Initialize(ETextureFormat fmt_, unsigned __int64 width_, unsigned __int64 height_, unsigned __int64 depth_, unsigned __int64 arraysize_, CSymbol64 name_,
                                unsigned int computetarget_, unsigned int autogenmips_, EMSAAMode msaamode_, EEQAASamples equaamode_, unsigned int resolveable_,
                                SGRTAllocator allocator_, SGRTAllocator resolveallocator_)
{
    width = CMath::Max<unsigned __int64>(width_, 1);
    height = CMath::Max<unsigned __int64>(height_, 1);
    depth = CMath::Max<unsigned __int64>(depth_, 1);
    format = fmt_;
    name = name_;
    createcomputetarget = computetarget_;
    autogenmips = autogenmips_;
    msaamode = msaamode_;
    eqaamode = equaamode_;
    resolvable = resolveable_;
    arraysize = arraysize_;
    allocator = allocator_;
    resolveallocator = resolveallocator_;
    RAD_ASSERT(arraysize <= kMaxRTArraySize && arraysize != 0);

    unsigned __int64 nummips = 1;
    if (autogenmips)
        nummips = NumMipMaps(width, height);
    SGRTAllocator *rtallocator = &allocator;
    if (resolvable && msaamode == eMSAANone)
        rtallocator = &resolveallocator;

    if (depth_ > 1) {
        RAD_ASSERT(arraysize == 1);
        RAD_ASSERT(msaamode == eMSAANone);
        RAD_ASSERT(computetarget_);
        CGSurfaceManager::CreateTexture3D(texture, width, height, depth, memsize, nummips, format, computetarget_, autogenmips, *rtallocator, name.String());
    } else {
        const unsigned int usecomputetarget = computetarget_ && msaamode == eMSAANone;
        CGSurfaceManager::CreateTexture2D(texture, width, height, memsize, format, nummips, 0, arraysize, usecomputetarget, autogenmips, msaamode, eqaamode, 0, *rtallocator, name.String());
        rt = CGSurfaceManager::CreateRenderTargetFromTexture(texture, format, msaamode, eqaamode, name.String());
        if (format == eR8G8B8A8eUNORM || format == eR8G8B8A8eSRGB)
            srgbtarget = CGSurfaceManager::CreateRenderTargetFromTexture(texture, eR8G8B8A8eSRGB, msaamode, eqaamode, name.String());
    }
    if (arraysize > 1) {
        CGSurfaceManager::CreateRenderTargetArrayFromTexture(texture, format, msaamode, eqaamode, rtslices, name.String());
        CGSurfaceManager::CreateTexture2DArraySlices(texture, texarrayslices, 16, name.String());
    }

    if (resolvable) {
        CFixedStringT<64> resolvename(name.String());
        resolvename.Append("_resolve");
        if (msaamode != eMSAANone) {
            CGSurfaceManager::CreateTexture2D(resolvetexture, width, height, memsize, format, nummips, 0, 1, computetarget_, autogenmips, eMSAANone, eEQAASamples1x, 0, resolveallocator, resolvename.Ascii());
            resolvetarget = CGSurfaceManager::CreateRenderTargetFromTexture(resolvetexture, format, eMSAANone, eEQAASamples1x, resolvename.Ascii());
        } else {
            CGSurfaceManager::CloneTex2DDescriptor(resolvetexture, texture, resolvename.Ascii());
            resolvetarget = SGRenderTarget();
        }
    } else {
        resolvetexture = SGTextureData();
        resolvetarget = SGRenderTarget();
    }

    if (computetarget_ && msaamode == eMSAANone)
        textureoutput = CGSurfaceManager::CreateOutputTexture(texture, format, name_.String());
    else if (computetarget_ && msaamode != eMSAANone && resolvable)
        textureoutput = CGSurfaceManager::CreateOutputTexture(resolvetexture, format, name_.String());
    return 0;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
int CGRenderTexture::Destroy()
{
    Cleanup(1);
    allocator.allocator = 0;
    resolveallocator.allocator = 0;
    return 0;
}
}

namespace NRadEngine {
int CGRenderTexture::Initialize(ETextureFormat fmt_, unsigned __int64 width_, unsigned __int64 height_, unsigned __int64 depth_, unsigned __int64 arraysize_, CSymbol64 name_, unsigned int computetarget_,
    unsigned int autogenmips_, EMSAAMode msaamode_, EEQAASamples eqaamode_, unsigned int resolveable_, CGRenderTargetAllocator &rtallocator, ERenderTargetBucket bucket, ERenderTargetBucket resolvebucket) {
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    SGRTAllocator resolvealloc = rtallocator.BucketAllocator(resolvebucket);
    return Initialize(fmt_, width_, height_, depth_, arraysize_, name_, computetarget_, autogenmips_, msaamode_, eqaamode_, resolveable_, bucketalloc, resolvealloc);
}
}

namespace NRadEngine {
int CGRenderTexture::BeforeResize()
{
    Cleanup(0);
    return 0;
}
}

namespace NRadEngine {
int CGRenderTexture::Resize(unsigned __int64 nwidth, unsigned __int64 nheight, unsigned __int64 ndepth, EMSAAMode msaamode_, EEQAASamples eqaamode_)
{
    width = nwidth;
    height = nheight;
    depth = ndepth;
    msaamode = msaamode_;
    eqaamode = eqaamode_;
    return Initialize(format, nwidth, nheight, ndepth, arraysize, name, createcomputetarget, autogenmips, msaamode_, eqaamode_, resolvable, allocator, resolveallocator);
}
}
namespace NRadEngine {
void CGRenderTexture::GenerateMipMaps(SGThreadContext &context)
{
    CGRawInterface::GenerateMips(context, texture);
}
}
