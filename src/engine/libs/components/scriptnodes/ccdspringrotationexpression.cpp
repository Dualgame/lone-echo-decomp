#include "engine/libs/components/scriptnodes/ccdspringrotationexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CCDSpringRotationExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.out_velocity = velocity;
    output.out_current = current;
    output.out_current.FastSmoothCD(target, output.out_velocity, smoothtime, deltatime);
}
}
