#include "engine/libs/components/scriptnodes/ccdspringrealexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
void CCDSpringRealExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.out_velocity = velocity;
    output.out_current = CMathUtil::smoothcd_(current, target, output.out_velocity, smoothtime, deltatime);
}
}
