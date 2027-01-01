#include "engine/libs/components/scriptnodes/crotationtoangleaxisexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CRotationToAngleAxisExpression::operator()(SOutput &output, SScriptThread &context) const {
    rotation.ToAngleAxis(output.angle, output.axis);
}
}
