#pragma once
#include "engine/libs/numerics/c3vector.h"

namespace NRadEngine {
inline void Tangential(const C3Vector &v, const C3Vector &n, float &ndot, C3Vector &tangent, float &mag) {
    ndot = C3Vector::Dot(v, n);
    tangent = v - ndot * n;
    mag = tangent.Mag();
    if (1.1920929e-07f < mag)
        tangent *= 1.0f / mag;
    else {
        tangent = C3Vector(0.0f);
        mag = 0.0f;
    }
}
}

#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphzone.h"
#include <math.h>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline void Friction(CPhZone *zone, const CPhBody *a, const CPhBody *b, float normfmag, float &sf, float &df) {
    RAD_ASSERT(normfmag >= 0.0f);
    if (zone->FrictionDisabled()) {
        sf = df = 0.0f;
    } else if (a->FrictionOverride() || b->FrictionOverride()) {
        sf = df = HUGE_VALF;
    } else if (a->FriExclude().True(b->BodyType().Flags()) || b->FriExclude().True(a->BodyType().Flags())) {
        sf = df = 0.0f;
    } else {
        sf = CMath::Min(a->StaticFriction(), b->StaticFriction()) * normfmag;
        df = CMath::Min(a->DynamicFriction(), b->DynamicFriction()) * normfmag;
    }
}
inline C3Vector ResolutionBias(const C3Vector &nrm) { return nrm * 0.0003f; }
}

#include "engine/libs/physics/cphgeo.h"
namespace NRadEngine {
static unsigned int EffectSphereConvexSeparation(const CPhBody &ba, const CPhBody &bb) {
    const C3Vector axis = (bb.COMImmediate() - ba.COMImmediate()).Normalized();
    const SPhGeoSphere &ga = ba.Geo().Sphere();
    const SPhGeoSphere &gb = bb.Geo().Sphere();
    const float radii = ga.sphradius + ga.sphpadding + gb.sphradius + gb.sphpadding;
    const float maxa = CGeoMath::SupportMax(axis, ba.PRange(), CGeoMath::SCluster(0, 0, 0));
    const float minb = CGeoMath::SupportMin(axis, bb.PRange(), CGeoMath::SCluster(0, 0, 0));
    return minb - maxa > radii;
}
}
