#include "engine/libs/components/scriptnodes/crotatevectorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CRotateVectorExpression::operator()(SOutput &output, SScriptThread &context) const {
    CQuaternion rotation;
    rotation.FromEulerAngles(eulerangles.y * 0.0174532924f, eulerangles.x * 0.0174532924f, eulerangles.z * 0.0174532924f);
    output.output = vector * rotation;
}
}
