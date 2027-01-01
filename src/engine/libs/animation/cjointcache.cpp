#include "engine/libs/animation/cjointcache.h"
#include "animation/data/skeletontypes.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
void CJointCache::Initialize(const CTable<CSymbol64> &joints, const CSkeletonData &skeleton)
{
    for (unsigned int i = 0; i < joints.Used(); i++) {
        unsigned int jointidx = skeleton.JointLookup(joints[i]);
        cache.Grow();
        SCachedJoint &joint = cache[cache.Used() - 1];
        joint.jointidx = jointidx;
        if (skeleton.NonUniformJointScale()) {
            const CTransfQS *objectjoints = static_cast<const CTransfQS *>(skeleton.ObjectJoints().Get());
            joint.transform.T() = objectjoints[jointidx].T();
            joint.transform.R() = objectjoints[jointidx].R();
            joint.transform.SetS(objectjoints[jointidx].S().x);
        } else
            joint.transform = static_cast<const CTransfQ *>(skeleton.ObjectJoints().Get())[jointidx];
    }
}
}

#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/data/canimpose.h"
namespace NRadEngine {
void CJointCache::Update(const CAnimPose &pose, const CAnimSampleMask *mask)
{
    if (!mask) {
        if (!pose.Skeleton().NonUniformJointScale()) {
            const CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
            for (unsigned __int64 i = 0; i < cache.Used(); i++) {
                SCachedJoint &joint = cache[i];
                joint.transform = posejoints[joint.jointidx];
            }
        } else {
            const CTransfQS *posejoints = pose.TransformNUUsage(eJointTransformNU);
            for (unsigned __int64 i = 0; i < cache.Used(); i++) {
                SCachedJoint joint = cache[i];
                joint.transform.T() = posejoints[joint.jointidx].T();
                joint.transform.R() = posejoints[joint.jointidx].R();
                joint.transform.S() = posejoints[joint.jointidx].S().x;
            }
        }
    } else {
        if (!pose.Skeleton().NonUniformJointScale()) {
            const CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
            for (unsigned __int64 i = 0; i < cache.Used(); i++) {
                SCachedJoint &joint = cache[i];
                if (mask->TransformTUsage(eJointTransform, joint.jointidx))
                    joint.transform.T() = posejoints[joint.jointidx].T();
                if (mask->TransformRUsage(eJointTransform, joint.jointidx))
                    joint.transform.R() = posejoints[joint.jointidx].R();
                if (mask->TransformSUsage(eJointTransform, joint.jointidx))
                    joint.transform.S() = posejoints[joint.jointidx].S();
            }
        } else {
            const CTransfQS *posejoints = pose.TransformNUUsage(eJointTransformNU);
            for (unsigned __int64 i = 0; i < cache.Used(); i++) {
                SCachedJoint joint = cache[i];
                if (mask->NonUniformTransformUsage(eJointTransformNU, joint.jointidx)) {
                    joint.transform.T() = posejoints[joint.jointidx].T();
                    joint.transform.R() = posejoints[joint.jointidx].R();
                    joint.transform.S() = posejoints[joint.jointidx].S().x;
                }
            }
        }
    }
}
}
