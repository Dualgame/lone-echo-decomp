#include "animation/data/animtreetypes.h"
#include "animation/canimsamplemask.h"
#include "animation/data/skeletontypes.h"
#include "numerics/cmath.h"
namespace NRadEngine {
void UnpackMask(char *maskmem, const SEvalMask &src, CAnimSampleMask &dst, const CSkeletonData &skeleton) {
    if (src.enabled) {
        if (maskmem)
            dst.Initialize(maskmem, &skeleton);
        else
            dst.Initialize(&skeleton);
        dst.SetEnabled(0);
        dst.Flood(1);
    }
    if (src.enabled) {
        dst.SetEnabled(1);
        const unsigned __int64 numjoints = CMath::Min(src.joints.count, skeleton.JointTree().Used());
        if (skeleton.NonUniformJointScale()) {
            for (unsigned __int64 i = 0; i < numjoints; ++i) {
                if (!src.joints.weights[i])
                    dst.SetNonUniformTransformUsage(eJointTransformNU, i, 0);
            }
        } else {
            for (unsigned __int64 i = 0; i < numjoints; ++i) {
                if (!src.joints.weights[i])
                    dst.SetTransformUsage(eJointTransform, i, 0);
            }
        }
        const unsigned __int64 numgamenavs = CMath::Min(src.gamenavs.count, skeleton.CountUsage(eGameNav));
        for (unsigned __int64 i = 0; i < numgamenavs; ++i) {
            if (!src.gamenavs.weights[i])
                dst.SetRealUsage(eGameNav, i, 0);
        }
        const unsigned __int64 numfootpredicts = CMath::Min(src.footpredicts.count, skeleton.CountUsage(eGameFootPredict));
        for (unsigned __int64 i = 0; i < numfootpredicts; ++i) {
            if (!src.footpredicts.weights[i])
                dst.SetTransformUsage(eGameFootPredict, i, 0);
        }
        const unsigned __int64 numparents = CMath::Min(src.gameitemparents.count, skeleton.CountUsage(eGameItemParents));
        for (unsigned __int64 i = 0; i < numparents; ++i) {
            if (!src.gameitemparents.weights[i])
                dst.SetSymbolUsage(eGameItemParents, i, 0);
        }
        const unsigned __int64 numblendshapes = CMath::Min(src.blendshapes.count, skeleton.CountUsage(eBlendShapeWeight));
        for (unsigned __int64 i = 0; i < numblendshapes; ++i) {
            if (!src.blendshapes.weights[i])
                dst.SetRealUsage(eBlendShapeWeight, i, 0);
        }
        const unsigned __int64 nummaterials = CMath::Min(src.materials.count, skeleton.CountUsage(eMaterialReal));
        for (unsigned __int64 i = 0; i < nummaterials; ++i) {
            if (!src.materials.weights[i])
                dst.SetRealUsage(eMaterialReal, i, 0);
        }
        const unsigned __int64 nummaterialmasks = CMath::Min(src.materialmaskweights.count, skeleton.CountUsage(eMaterialMaskWeight));
        for (unsigned __int64 i = 0; i < nummaterialmasks; ++i) {
            if (!src.materialmaskweights.weights[i])
                dst.SetRealUsage(eMaterialMaskWeight, i, 0);
        }
        const unsigned __int64 numsimpleanimation = CMath::Min(src.simpleanimation.count, skeleton.CountUsage(eSimpleReal));
        for (unsigned __int64 i = 0; i < numsimpleanimation; ++i) {
            if (!src.simpleanimation.weights[i])
                dst.SetRealUsage(eSimpleReal, i, 0);
        }
    }
}
}
