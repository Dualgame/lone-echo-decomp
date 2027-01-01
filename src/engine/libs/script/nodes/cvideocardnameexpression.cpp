#include "engine/libs/script/nodes/cvideocardnameexpression.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CVideoCardNameExpression::CVideoCardNameExpression() : adapteridx(0) {}
namespace NRadEngine {
void CVideoCardNameExpression::operator()(CVideoCardNameExpression::SOutput &output, SScriptThread &context) const
{
    output.output = CGS::GetAdapterName(adapteridx);
}
}
