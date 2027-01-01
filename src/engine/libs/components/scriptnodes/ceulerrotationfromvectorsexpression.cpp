#include "components/scriptnodes/ceulerrotationfromvectorsexpression.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "components/scriptnodes/cactivecheckpointexpression.h"
#include "script/scriptutils.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"

namespace NRadEngine {
void CEulerRotationFromVectorsExpression::operator()(SOutput &output, SScriptThread &context) const {
    CQuaternion quaternion(base.Normalized(), goal.Normalized());
    float yaw, pitch, roll = 0.0f;
    quaternion.ToEulerAngles(yaw, pitch, roll);
    output.output = C3Vector(pitch * 57.29578f, yaw * 57.29578f, roll * 57.29578f);
}
}
