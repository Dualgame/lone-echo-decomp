#include "engine/libs/components/scriptnodes/cbuildrotationexpression.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/cquaternion.h"
namespace NRadEngine {
void CBuildRotationExpression::operator()(SOutput &output, SScriptThread &) const {
    C3Vector u = up;
    C3Vector f = forward;
    float upm = up.Mag();
    if (upm != 0.0f)
        u *= 1.0f / upm;
    float forwardm = forward.Mag();
    if (forwardm != 0.0f)
        f *= 1.0f / forwardm;
    C3Vector r = C3Vector::Cross(u, f);
    float rm = r.Mag();
    if (rm != 0.0f)
        r *= 1.0f / rm;
    u = C3Vector::Cross(f, r);
    output.rotation = CQuaternion::QFromRotationMatrix(C33Matrix(r, u, f));
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
