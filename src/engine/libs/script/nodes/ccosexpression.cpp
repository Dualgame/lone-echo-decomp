#include "engine/libs/script/nodes/ccosexpression.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CCosExpression::CCosExpression() : input(0.0f) {}
namespace NRadEngine {
void CCosExpression::operator()(CCosExpression::SOutput &output, SScriptThread &context) const
{
    const float angle = indegrees ? input * 0.0174532924f : input;
    output.output = CMath::Cos(angle);
}
}
