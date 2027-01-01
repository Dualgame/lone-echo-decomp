#include "engine/libs/animation/canimphysics.h"
#include "engine/libs/physics/cphskeleton.h"
namespace NRadEngine {
void CAnimPhysics::ProcessPhysicsPose(CAnimPose &pose, SPerAnimTypeTRS<CAnimPoseFlags> &valids, SAnimPhysicsPoseParams &params)
{
    CPhSkeleton *pskel = params.physicsskeleton;
    if (pskel && !pskel->Sleeping()) {
        pskel->PoseImmediate(pose);
        if (params.posecache)
            params.posecache->Copy(pose);
    } else if (params.posecache) {
        pose.Copy(*params.posecache);
    }
}
}
