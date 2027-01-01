#include <float.h>
#include "numerics/cmath.h"
#include "essentials/cstream.h"
#include "containers/cflags.h"
#include "numerics/c3ivector.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "containers/cgrid3d.h"
namespace NRadEngine {
float CGrid3D::Filter(const C3Vector &at) const
{
    C3Vector r(false);
    C3Vector p = at - hcsize;
    C3Vector w(false);
    w.x = 1.0f + (p.x - bounds.b.x) * csize_.x;
    w.y = 1.0f + (p.y - bounds.b.y) * csize_.y;
    w.z = 1.0f + (p.z - bounds.b.z) * csize_.z;

    w.x = CMath::Clamp(w.x, 0.0f, (float)dims.x - 1.0f);
    w.y = CMath::Clamp(w.y, 0.0f, (float)dims.y - 1.0f);
    w.z = CMath::Clamp(w.z, 0.0f, (float)dims.z - 1.0f);

    int x = CMath::RealToInt32_Floor(w.x);
    int y = CMath::RealToInt32_Floor(w.y);
    int z = CMath::RealToInt32_Floor(w.z);

    r.x = w.x - x;
    r.y = w.y - y;
    r.z = w.z - z;
    if (x == dims.x - 1) {
        --x;
        r.x = 1.0f;
    }
    if (y == dims.y - 1) {
        --y;
        r.y = 1.0f;
    }
    if (z == dims.z - 1) {
        --z;
        r.z = 1.0f;
    }

    const float c000 = cells[Map(x, y, z)], c100 = cells[Map(x + 1, y, z)];
    const float c010 = cells[Map(x, y + 1, z)], c110 = cells[Map(x + 1, y + 1, z)];
    const float c001 = cells[Map(x, y, z + 1)], c101 = cells[Map(x + 1, y, z + 1)];
    const float c011 = cells[Map(x, y + 1, z + 1)], c111 = cells[Map(x + 1, y + 1, z + 1)];
    float x0 = CMath::Lerp(r.x, c000, c100);
    float x1 = CMath::Lerp(r.x, c010, c110);
    float x2 = CMath::Lerp(r.x, c001, c101);
    float x3 = CMath::Lerp(r.x, c011, c111);
    float y0 = CMath::Lerp(r.y, x0, x1);
    float y1 = CMath::Lerp(r.y, x2, x3);
    float z0 = CMath::Lerp(r.z, y0, y1);
    return z0;
}
}
namespace NRadEngine {

C3Vector CGrid3D::Gradient(const C3Vector &at, float &d, float eps, unsigned int precise) const
{
    eps = 0.001f;
    d = Filter(at);
    C3Vector n = precise ?
        C3Vector(Filter(C3Vector(at.x + eps, at.y, at.z)) - Filter(C3Vector(at.x - eps, at.y, at.z)),
                 Filter(C3Vector(at.x, at.y + eps, at.z)) - Filter(C3Vector(at.x, at.y - eps, at.z)),
                 Filter(C3Vector(at.x, at.y, at.z + eps)) - Filter(C3Vector(at.x, at.y, at.z - eps))) :
        C3Vector(Filter(C3Vector(at.x + eps, at.y, at.z)) - d,
                 Filter(C3Vector(at.x, at.y + eps, at.z)) - d,
                 Filter(C3Vector(at.x, at.y, at.z + eps)) - d);

    float mag = n.Mag();
    if (mag < FLT_EPSILON) {
        d = INFINITY;
        return C3Vector(0.0f);
    }

    return n / mag;
}

}
namespace NRadEngine {
float CGrid3D::SampleAnywhere(const C3Vector &at, C3Vector &normal, float eps, unsigned int precise) const
{
    float d = INFINITY;

    if (ValidAt(at)) {
        normal = Gradient(at, d, eps, precise);
    } else {
        C3Vector p = at;
        p.x = CMath::Clamp(p.x, bounds.b.x, bounds.t.x);
        p.y = CMath::Clamp(p.y, bounds.b.y, bounds.t.y);
        p.z = CMath::Clamp(p.z, bounds.b.z, bounds.t.z);

        for (int i = 0; i < 6; i++) {
            C3Vector g = Gradient(p, d, eps, precise);
            g.SetMag(d);
            p -= g;

            C3Vector bt, tt;
            CMath::Unlerp(p.x, at.x, bounds.b.x, bt.x);
            CMath::Unlerp(p.y, at.y, bounds.b.y, bt.y);
            CMath::Unlerp(p.z, at.z, bounds.b.z, bt.z);
            CMath::Unlerp(p.x, at.x, bounds.t.x, tt.x);
            CMath::Unlerp(p.y, at.y, bounds.t.y, tt.y);
            CMath::Unlerp(p.z, at.z, bounds.t.z, tt.z);

            float t = 1.0f;
            if (bt.x >= 0.0f && bt.x <= 1.0f) t = CMath::Min(t, bt.x);
            if (bt.y >= 0.0f && bt.y <= 1.0f) t = CMath::Min(t, bt.y);
            if (bt.z >= 0.0f && bt.z <= 1.0f) t = CMath::Min(t, bt.z);
            if (tt.x >= 0.0f && tt.x <= 1.0f) t = CMath::Min(t, tt.x);
            if (tt.y >= 0.0f && tt.y <= 1.0f) t = CMath::Min(t, tt.y);
            if (tt.z >= 0.0f && tt.z <= 1.0f) t = CMath::Min(t, tt.z);

            p = CMath::Lerp(t, p, at);
        }

        normal = at - p;
        float mag = normal.Mag();
        if (mag < FLT_EPSILON)
            normal = Gradient(p, d, eps, precise);

        d = Filter(p) + mag;
    }

    float mag = normal.Mag();
    if (mag > FLT_EPSILON && d != INFINITY) {
        normal /= mag;
    } else {
        normal = C3Vector(0.0f);
        d = INFINITY;
    }

    return d;
}
}

namespace NRadEngine {

int CGrid3D::AttachToStream(CStream &s)
{
    int erval = cells.AttachToStream(s);
    if (erval)
        return erval;

    return 0;
}

}
namespace NRadEngine {

}
