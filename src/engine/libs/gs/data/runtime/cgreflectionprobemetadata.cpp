#include "engine/libs/gs/data/cgreflectionprobemetadata.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/intersections.h"
namespace NRadEngine {
unsigned int GetReflectionProbeIndex(const SReflectionProbeMetaData &data, unsigned int checkvolumes, const CSphere &boundingsphere, float &mindist)
{
    unsigned int mapidx = 0xffffffff;
    unsigned int intersected = 0;

    const unsigned __int64 numboxes = checkvolumes ? data.boxes.Used() : 0;
    for (unsigned __int64 i = 0; i < numboxes; ++i) {
        const SGProbeBox &box = data.boxes[i];
        CSphere sphereobbspace;
        sphereobbspace.c = boundingsphere.c - box.pos;
        sphereobbspace.c = CQuaternion::Transform(sphereobbspace.c, box.invrot);
        sphereobbspace.r = boundingsphere.r;
        float dist = 0.0f;
        const unsigned int intersects = IntersectsSphereBox(sphereobbspace, box.box, dist);
        if (intersects && dist < mindist) {
            mapidx = box.probeidx;
            mindist = dist;
            intersected = 1;
        } else if (!intersected && dist < mindist) {
            mapidx = box.probeidx;
            mindist = dist;
        }
    }

    const unsigned __int64 numspheres = checkvolumes ? data.spheres.Used() : 0;
    for (unsigned __int64 i = 0; i < numspheres; ++i) {
        const SGProbeSphere &sphere = data.spheres[i];
        float dist;
        const unsigned int intersects = IntersectsSphereSphere(sphere.sphere, boundingsphere, dist);
        if (intersects && dist < mindist) {
            mapidx = sphere.probeidx;
            mindist = dist;
            intersected = 1;
        } else if (!intersected && dist < mindist) {
            mapidx = sphere.probeidx;
            mindist = dist;
        }
    }

    const unsigned __int64 numpoints = data.points.Used();
    for (unsigned __int64 pointidx = 0; pointidx < numpoints; ++pointidx) {
        const SGProbePoint &point = data.points[pointidx];
        const float dist = (point.point - boundingsphere.c).SquaredMag();
        if (dist < mindist) {
            mapidx = point.probeidx;
            mindist = dist;
        }
    }
    return mapidx;
}
}

namespace NRadEngine {
unsigned __int64 SReflectionProbeMetaData::NumProbes() const
{
    return boundingboxes.Used();
}
unsigned __int64 SReflectionProbeMetaData::GetProbeOffset(unsigned __int64 idx, unsigned __int64 &size) const
{
    const unsigned __int64 offset = gpuoffsets[idx];
    unsigned __int64 probesize;
    if (idx + 1 == gpuoffsets.Used())
        probesize = gpumemsize - offset;
    else
        probesize = gpuoffsets[idx + 1] - offset;
    size = probesize;
    return size ? offset : (unsigned __int64)-1;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
namespace NRadEngine {
int SGProbeBoundingBox::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, rotation, RAD_SYM("rotation")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, probepos, RAD_SYM("probepos")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, min, RAD_SYM("min")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, max, RAD_SYM("max")));
    for (unsigned int i = 0; i < sizeof(normalizations) / sizeof(normalizations[0]); ++i)
        RAD_RETURN_ON_ERROR(SerializeItem(s, normalizations[i], RAD_SYM("normalizations[i]")));
    return 0;
}
int SGProbeBox::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, invrot, RAD_SYM("invrot")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pos, RAD_SYM("pos")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, box, RAD_SYM("box")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, probeidx, RAD_SYM("probeidx")));
    return 0;
}
int SGProbeSphere::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphere, RAD_SYM("sphere")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, probeidx, RAD_SYM("probeidx")));
    return 0;
}
int SGProbePoint::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, point, RAD_SYM("point")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, probeidx, RAD_SYM("probeidx")));
    return 0;
}
int SReflectionProbeMetaData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, boxes, RAD_SYM("boxes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spheres, RAD_SYM("spheres")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, points, RAD_SYM("points")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, mipcounts, RAD_SYM("mipcounts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, boundingboxes, RAD_SYM("boundingboxes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, gpuoffsets, RAD_SYM("gpuoffsets")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, gpumemsize, RAD_SYM("gpumemsize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, textureformat, RAD_SYM("textureformat")));
    return 0;
}
}
