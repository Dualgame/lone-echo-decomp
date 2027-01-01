#include "numerics/ctransf.h"
#include "numerics/csphere.h"
#include "numerics/ccylinder.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include <float.h>

namespace NRadEngine {

unsigned int CCylinder::Intersects(const C3Vector &p) const {
    C3Vector d = p - base;
    float h = axis.Mag();
    if (h > FLT_EPSILON) {
        d = d * CQuaternion((1.0f / h) * axis, C3Vector::unity);
    }
    return CMath::Hypot(d.x, d.z) < radius && d.y > 0.0f && d.y < h;
}

unsigned int CCylinder::Intersects(const CSphere &s) const {
    C3Vector d = s.c - base;
    float h = axis.Mag();
    if (h > FLT_EPSILON) {
        d = d * CQuaternion((1.0f / h) * axis, C3Vector::unity);
    }
    float dist = CMath::Hypot(d.x, d.z);
    if (dist < radius)
        return d.y > -s.r && d.y < s.r + h;
    if (d.y < 0.0f)
        return CMath::Hypot(dist - radius, -d.y) < s.r;
    if (d.y > h)
        return CMath::Hypot(dist - radius, d.y - h) < s.r;
    return dist < radius + s.r;
}

unsigned int CCylinder::Encloses(const CSphere &s) const {
    C3Vector d = s.c - base;
    float h = axis.Mag();
    if (h > FLT_EPSILON) {
        d = d * CQuaternion((1.0f / h) * axis, C3Vector::unity);
    }
    float dist = CMath::Hypot(d.x, d.z);
    if (dist < radius - s.r)
        return d.y - s.r > 0.0f && s.r + d.y < h;
    if (d.y < s.r)
        return 0;
    if (d.y > h - s.r)
        return 0;
    return s.r + dist < radius;
}

CCylinder CCylinder::Transform(const CTransfQ &xform) const {
    return CCylinder(base * xform, axis * xform.r, radius);
}

}
