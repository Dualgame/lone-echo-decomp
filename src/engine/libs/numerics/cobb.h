#pragma once
#include "numerics/cquaternion.h"
#include "numerics/cbox.h"
#include "numerics/ctransf.h"

namespace NRadEngine {

class CSphere;
class CRay;

class COBB {
public:
    C3Vector center;
    CQuaternion ori;
    C3Vector halfdims;
protected:
    void Init(const CBox &, CTransfQ);
public:
    COBB() : center(), ori(), halfdims() {}
    COBB(const CBox &, const CTransfQ &);
    COBB(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    COBB(const C3Vector &, const CQuaternion &, const C3Vector &);
    void ComputePoints(C3Vector *const) const;
    void ComputeAABB(CBox *) const;
    unsigned int Intersects(const C3Vector &) const;
    unsigned int Intersects(const CSphere &) const;
    unsigned int Intersects(const COBB &) const;
    unsigned int Intersects(const CBox &) const;
    unsigned int IntersectsRay(const CRay &) const;
    unsigned int Encloses(const C3Vector &) const;
    unsigned int Encloses(const CSphere &) const;
    unsigned int HasZeroVolume() const;
    float Volume() const;
    C3Vector PointClosestTo(const C3Vector &) const;
    C3Vector ClosestSurfacePointTo(const C3Vector &) const;
    COBB Transform(const CTransfQ &) const;
    void Translate(const C3Vector &);
    const C3Vector &Center() const { return center; }
    const CQuaternion &Orientation() const { return ori; }
    const CTransfQ TransfQ() const { return CTransfQ(center, ori, 1.0f); }
    const C3Vector &HalfDims() const { return halfdims; }
    C3Vector Axis(unsigned int i) const {
        C33Matrix rotmat = ori;
        return *reinterpret_cast<const C3Vector *>(rotmat.Access() + i * 3);
    }
    float AxisMag(unsigned int i) const { return halfdims[i]; }
    template <class I> int Inspect(I &);
};

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int COBB::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(center, "Position");
    RAD_INSPECT_AS(ori, "Orientation");
    RAD_INSPECT_AS(halfdims, "HalfSize");
    return 0;
}
}
