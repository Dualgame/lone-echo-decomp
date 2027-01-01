#include "engine/libs/script/nodes/cequalexpression.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CEqualExpression::CEqualExpression() : inputA(0.0f), inputB(0.0f) {}

namespace NRadEngine {
void CEqualExpression::operator()(CEqualExpression::SOutput &output, SScriptThread &context) const
{
    output.output = (float)CMath::FuzzyCmpEQ(inputA, inputB, 1.1920929e-07f);
}
}
