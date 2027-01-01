#include "engine/libs/script/nodes/cactiveviewportmaskexpression.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CActiveViewportMaskExpression::CActiveViewportMaskExpression() {}
namespace NRadEngine {
void CActiveViewportMaskExpression::operator()(CActiveViewportMaskExpression::SOutput &output, SScriptThread &context) const
{
    output.output = CGRenderConfig::ActiveViewportMask();
}
}
