#include "engine/libs/script/nodes/csinexpression.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSinExpression::CSinExpression() : input(0.0f) {}
namespace NRadEngine {
void CSinExpression::operator()(CSinExpression::SOutput &output, SScriptThread &context) const
{
    const float angle = indegrees ? input * 0.0174532924f : input;
    output.output = CMath::Sin(angle);
}
}
