#include "engine/libs/animation/data/animtypes.h"
#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctable.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
static const struct {
    unsigned __int64 type;
    const char *name;
    const char *usageid;
} kChannelUsageProperties[] = {
    {eTransfQChannel, "Joint", "joint"},
    {eTransfQSChannel, "Non uniform joint", "jointnu"},
    {eRealChannel, "Blendshape weight", "blendshapeweight"},
    {eRealChannel, "Material property", "materialreal"},
    {eRealChannel, "Weighted mask weight", "weightedmaskweight"},
    {eRealChannel, "Simple real", "simplereal"},
    {eTransfQChannel, "Camera transform", "cameratransform"},
    {eRealChannel, "Camera real", "camerareal"},
    {eSymbolChannel, "Camera symbol", "camerasymbol"},
    {eRealChannel, "Light intensity", "lightreal"},
    {eRealChannel, "Physics skin cluster", "physicsskincluster"},
    {eRealChannel, "Game nav channels", "gamenav"},
    {eTransfQChannel, "Game foot predict", "gamefootpredict"},
    {eSymbolChannel, "Game item parents", "gameitemparent"},
};

const char *ChannelUsageName(unsigned __int64 usage) {
    RAD_ASSERT(usage < eNumChannelUsages);
    return kChannelUsageProperties[usage].name;
}

EAnimChannelType ChannelUsageType(unsigned __int64 usage) {
    RAD_ASSERT(usage < eNumChannelUsages);
    return (EAnimChannelType)kChannelUsageProperties[usage].type;
}

const char *ChannelUsageID(unsigned __int64 usage) {
    RAD_ASSERT(usage < eNumChannelUsages);
    return kChannelUsageProperties[usage].usageid;
}
}

namespace NRadEngine {
int SAnimPoseData::AttachToStream(CStream &stream)
{
    unsigned int tspace;
    RAD_RETURN_ON_ERROR(stream.Read(1, &tspace));
    space = (EJointPoseSpace)tspace;
    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromCurrent, 4));
    RAD_RETURN_ON_ERROR(reals.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(transforms.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(transformsnu.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(symbols.AttachToStream(stream));
    return 0;
}
}
