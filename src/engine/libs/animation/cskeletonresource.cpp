#include "animation/cskeletonresource.h"
#include "resource/cresource.h"

namespace NRadEngine {
void CSkeletonResource::Reset() {}
}

namespace NRadEngine {
int NRadEngine::CSkeletonResource::Load(NRadEngine::SResourceLoadContext &context)
{
    int erval = skeldata.AttachToStream(context.data[0]);
    if (erval == 0)
    {
        bindpose.InitializeAsBindPose(skeldata);
        erval = 0;
    }
    return erval;
}
}
