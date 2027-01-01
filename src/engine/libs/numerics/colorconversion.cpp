#include "numerics/c3vector.h"
namespace NRadEngine {
C3Vector ConvertRGBToHSV(const C3Vector& in) {
    C3Vector out;
    out.z = CMath::Max(in.x, CMath::Max(in.y, in.z));
    float c = out.z - CMath::Min(in.x, CMath::Min(in.y, in.z));
    if (c != 0.f) {
        out.y = c / out.z;
        C3Vector delta = (C3Vector(out.z) - in) / c;
        delta -= C3Vector(delta.z, delta.x, delta.y);
        delta.x += 2.f;
        delta.y += 4.f;
        if (in.x >= out.z) out.x = delta.z;
        else if (in.y >= out.z) out.x = delta.x;
        else out.x = delta.y;
        out.x = CMath::Frac(out.x / 6.f);
    }
    return out;
}
}
