#include "engine/libs/script/nodes/cexpblendexpression.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CExpBlendExpression::CExpBlendExpression() : input(0.0f) {}

namespace NRadEngine {
void CExpBlendExpression::operator()(CExpBlendExpression::SOutput &output, SScriptThread &context) const
{
    if (ascending)
        output.output = CMath::ExpBlend(input, p, s);
    else
        output.output = 1.0f - CMath::ExpBlend(input, p, s);
}
}
