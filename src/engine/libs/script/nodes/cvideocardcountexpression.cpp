#include "engine/libs/script/nodes/cvideocardcountexpression.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CVideoCardCountExpression::CVideoCardCountExpression() {}
namespace NRadEngine {
void CVideoCardCountExpression::operator()(CVideoCardCountExpression::SOutput &output, SScriptThread &context) const
{
    output.output = CGS::AdapterCount();
}
}
