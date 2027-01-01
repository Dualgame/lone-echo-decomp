#include "engine/libs/script/nodes/crotationfromforwardeulerexpression.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CRotationFromForwardEulerExpression::CRotationFromForwardEulerExpression() : dirvec(0.0f) {}

namespace NRadEngine {
void CRotationFromForwardEulerExpression::operator()(SOutput &output, SScriptThread &context) const {
    C3Vector dirvecnorm = dirvec.Normalized();
    CQuaternion todirvec(C3Vector::unitz, dirvecnorm);
    todirvec.ToEulerAngles(output.value_out.x, output.value_out.y, output.value_out.z);
    output.value_out.x *= 57.2957802f;
    output.value_out.y *= 57.2957802f;
    output.value_out.z *= 57.2957802f;
}
}
