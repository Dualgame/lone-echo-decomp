#include "numerics/ctransf.h"
#include "numerics/cbox.h"
#include "numerics/cray.h"
#include "numerics/cmath.h"

namespace NRadEngine {

template <class T> static inline void Swap(T &a, T &b) {
    T t = a;
    a = b;
    b = t;
}

unsigned int CRay::Intersects(const CBox &box, float &tmin, float &tmax) const {
    tmin = -HUGE_VALF;
    tmax = HUGE_VALF;
    if (CMath::Abs(dir.x) > 4.76837158e-7f) {
        float inv = 1.0f / dir.x;
        float t1 = (box.b.x - origin.x) * inv;
        float t2 = (box.t.x - origin.x) * inv;
        if (t1 > t2)
            Swap(t1, t2);
        tmin = t1;
        tmax = t2;
    }
    if (CMath::Abs(dir.y) > 4.76837158e-7f) {
        float inv = 1.0f / dir.y;
        float t1 = (box.b.y - origin.y) * inv;
        float t2 = (box.t.y - origin.y) * inv;
        if (t1 > t2)
            Swap(t1, t2);
        if (t1 > tmin)
            tmin = t1;
        if (t2 < tmax)
            tmax = t2;
        if (tmin > tmax)
            return 0;
    }
    if (CMath::Abs(dir.z) > 4.76837158e-7f) {
        float inv = 1.0f / dir.z;
        float t1 = (box.b.z - origin.z) * inv;
        float t2 = (box.t.z - origin.z) * inv;
        if (t1 > t2)
            Swap(t1, t2);
        if (t1 > tmin)
            tmin = t1;
        if (t2 < tmax)
            tmax = t2;
        if (tmin > tmax)
            return 0;
    }
    tmin = CMath::Max(tmin, 0.0f);
    tmax = CMath::Min(tmax, 1.0f);
    return tmax > tmin;
}

CRay CRay::Transform(const CTransfQ &xform) const {
    return CRay(origin * xform, dir * xform.r);
}

}
