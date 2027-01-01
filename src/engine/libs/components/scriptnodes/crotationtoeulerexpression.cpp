#include "engine/libs/components/scriptnodes/crotationtoeulerexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cquaternion.h"
namespace NRadEngine {
void CRotationToEulerExpression::operator()(SOutput &output, SScriptThread &context) const {
    float yaw;
    float pitch;
    float roll;
    CQuaternion(rotation).ToEulerAngles(yaw, pitch, roll);
    output.euler = C3Vector(pitch, yaw, roll) * 57.29578f;
}
}
