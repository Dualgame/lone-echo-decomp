#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGProbeBox; }
namespace NRadEngine { struct SGProbeSphere; }
namespace NRadEngine { struct SGProbePoint; }
namespace NRadEngine { struct SGProbeBoundingBox; }
#ifndef RAD_SGPROBEBOUNDINGBOX_DEFINED
#define RAD_SGPROBEBOUNDINGBOX_DEFINED
namespace NRadEngine {
struct SGProbeBoundingBox {
public:
    ::NRadEngine::C33Matrix rotation;
    ::NRadEngine::C3Vector probepos;
    ::NRadEngine::C3Vector min;
    ::NRadEngine::C3Vector max;
    ::NRadEngine::C4Vector normalizations[5];
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
#endif
namespace NRadEngine {
struct SGProbeBox {
public:
    ::NRadEngine::CQuaternion invrot;
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::CBox box;
    unsigned int probeidx;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGProbeBox) == 56, "sizeof NRadEngine::SGProbeBox");
static_assert(offsetof(::NRadEngine::SGProbeBox, invrot) == 0, "offsetof NRadEngine::SGProbeBox::invrot");
static_assert(offsetof(::NRadEngine::SGProbeBox, pos) == 16, "offsetof NRadEngine::SGProbeBox::pos");
static_assert(offsetof(::NRadEngine::SGProbeBox, box) == 28, "offsetof NRadEngine::SGProbeBox::box");
static_assert(offsetof(::NRadEngine::SGProbeBox, probeidx) == 52, "offsetof NRadEngine::SGProbeBox::probeidx");
namespace NRadEngine {
struct SGProbeSphere {
public:
    ::NRadEngine::CSphere sphere;
    unsigned int probeidx;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGProbeSphere) == 20, "sizeof NRadEngine::SGProbeSphere");
static_assert(offsetof(::NRadEngine::SGProbeSphere, sphere) == 0, "offsetof NRadEngine::SGProbeSphere::sphere");
static_assert(offsetof(::NRadEngine::SGProbeSphere, probeidx) == 16, "offsetof NRadEngine::SGProbeSphere::probeidx");
namespace NRadEngine {
struct SGProbePoint {
public:
    ::NRadEngine::C3Vector point;
    unsigned int probeidx;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGProbePoint) == 16, "sizeof NRadEngine::SGProbePoint");
static_assert(offsetof(::NRadEngine::SGProbePoint, point) == 0, "offsetof NRadEngine::SGProbePoint::point");
static_assert(offsetof(::NRadEngine::SGProbePoint, probeidx) == 12, "offsetof NRadEngine::SGProbePoint::probeidx");
namespace NRadEngine {
struct SReflectionProbeMetaData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::SGProbeBox> boxes;
    ::NRadEngine::CTable<::NRadEngine::SGProbeSphere> spheres;
    ::NRadEngine::CTable<::NRadEngine::SGProbePoint> points;
    ::NRadEngine::CTable<unsigned int> mipcounts;
    ::NRadEngine::CTable<::NRadEngine::SGProbeBoundingBox> boundingboxes;
    ::NRadEngine::CTable<unsigned int> gpuoffsets;
    unsigned int gpumemsize;
    unsigned int textureformat;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned __int64 NumProbes() const;
    unsigned int HasData() const;
    unsigned __int64 GetProbeOffset(unsigned __int64, unsigned __int64 &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SReflectionProbeMetaData) == 344, "sizeof NRadEngine::SReflectionProbeMetaData");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, boxes) == 0, "offsetof NRadEngine::SReflectionProbeMetaData::boxes");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, spheres) == 56, "offsetof NRadEngine::SReflectionProbeMetaData::spheres");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, points) == 112, "offsetof NRadEngine::SReflectionProbeMetaData::points");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, mipcounts) == 168, "offsetof NRadEngine::SReflectionProbeMetaData::mipcounts");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, boundingboxes) == 224, "offsetof NRadEngine::SReflectionProbeMetaData::boundingboxes");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, gpuoffsets) == 280, "offsetof NRadEngine::SReflectionProbeMetaData::gpuoffsets");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, gpumemsize) == 336, "offsetof NRadEngine::SReflectionProbeMetaData::gpumemsize");
static_assert(offsetof(::NRadEngine::SReflectionProbeMetaData, textureformat) == 340, "offsetof NRadEngine::SReflectionProbeMetaData::textureformat");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGProbeBox::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(invrot);
    RAD_INSPECT(pos);
    RAD_INSPECT(box);
    RAD_INSPECT(probeidx);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SGProbeSphere::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(sphere);
    RAD_INSPECT(probeidx);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SGProbePoint::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(point);
    RAD_INSPECT(probeidx);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SReflectionProbeMetaData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(boxes, "boxes");
    RAD_INSPECT_TABLE(spheres, "spheres");
    RAD_INSPECT_TABLE(points, "points");
    RAD_INSPECT_TABLE(mipcounts, "mipcounts");
    RAD_INSPECT_TABLE(boundingboxes, "boundingboxes");
    RAD_INSPECT_TABLE(gpuoffsets, "gpuoffsets");
    RAD_INSPECT(gpumemsize);
    RAD_INSPECT(textureformat);
    return 0;
}
}
