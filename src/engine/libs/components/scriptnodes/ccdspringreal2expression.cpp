#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/components/scriptnodes/ccdspringreal2expression.h"
#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
void CCDSpringReal2Expression::operator()(SOutput &output, SScriptThread &) const {
    output.out_velocity = velocity;
    output.out_current = CMathUtil::smoothcd_(current, target, output.out_velocity, smoothtime, deltatime);
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
