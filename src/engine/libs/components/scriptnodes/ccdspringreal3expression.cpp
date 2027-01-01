#include "engine/libs/components/scriptnodes/ccdspringreal3expression.h"
#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
void CCDSpringReal3Expression::operator()(SOutput &output, SScriptThread &) const {
    output.out_velocity = velocity;
    output.out_current = CMathUtil::smoothcd_(current, target, output.out_velocity, smoothtime, deltatime);
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
