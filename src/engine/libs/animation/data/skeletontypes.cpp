#include "engine/libs/animation/data/skeletontypes.h"
#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
#include "containers/cmap.h"
#include "numerics/cquantizer.h"

namespace NRadEngine {
int SSkeletonGroup::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &name));
    RAD_RETURN_ON_ERROR(indices.AttachToStream(stream));
    return 0;
}
}

#include "engine/libs/io/serializers.h"
namespace NRadEngine {
int CSkeletonData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, name, 0));
    RAD_RETURN_ON_ERROR(usageoffsets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(bindpose.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(rigs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(jointhierarchy.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(jointgroups.AttachElementsToStream(stream));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, zerojointidx, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, synchjointidx, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, nonuniformjointscale, 0));
    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromCurrent, 4));
    RAD_RETURN_ON_ERROR(objectjoints.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(invobjectjoints.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(cameranames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(footpredicts.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(weightedmasks.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(materialprops.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(weightedmaskprops.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(skinclusters.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(blendshapes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(jointlookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(jointgrouplookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(cameralookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(footpredictlookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(riglookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(simpleanimationlookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(channelids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(aliasids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(aliasgroups.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(aliasindices.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(channellinks.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(quantizers.AttachElementsToStream(stream));
    return 0;
}
}
