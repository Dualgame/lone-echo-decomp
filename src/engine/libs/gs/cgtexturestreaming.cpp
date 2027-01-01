#include "gs/cgtexturestreaming.h"
#include "gs/cgtexturecache.h"
#include "essentials/cglobal.h"

#include "engine/libs/gs/cgtexturestreaming.h"
#include "engine/libs/gs/cgtexturestreamingresource.h"
#include "engine/libs/gs/cgtexturecache.h"
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
int CGTextureStreaming::Initialize(const CGTextureStreamingResource *resource_, unsigned __int64 maxsamples, float objpreloaddist_) {
    RAD_ASSERT(resource_ != nullptr);
    resource = resource_;
    const CGTextureStreamingData &tsdata = resource->TSData();
    objpreloaddist = objpreloaddist_;
    objectsystem = tsdata.ObjectSystem();
    const unsigned __int64 numtextures = tsdata.Textures().Used();
    if (numtextures == 0)
        return 0;
    CGTextureCache *cache = CGlobal<CGTextureCache, 0>::Instance();
    RAD_CHECK_RETURN(cache->RegisterStreamingSystem(resource, maxsamples, handle));
    return 0;
}
}

namespace NRadEngine {
int CGTextureStreaming::Shutdown()
{
    resource = 0;
    if (handle != 0xffffffff) {
        RAD_RETURN_ON_ERROR(CGlobal<CGTextureCache>::Instance()->UnregisterStreamingSystem(handle, objectsystem));
        handle = 0xffffffff;
    }
    return 0;
}
}

namespace NRadEngine {
void CGTextureStreaming::AddSamplePosition(const C3Vector& position, const CSphere& sphere) const
{
    if (handle != ~0u) {
        CGTextureCache* cache = CGlobal<CGTextureCache>::Instance();
        cache->AddSamplePosition(handle, objectsystem, position, sphere, objpreloaddist);
    }
}
}

namespace NRadEngine {
void CGTextureStreaming::ResetSamplePositions() const
{
    if (handle != 0xffffffff)
        CGlobal<CGTextureCache>::Instance()->ResetSamplePositions(handle, objectsystem);
}
}
