#include "engine/libs/script/nodes/cprintrealexpression.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CPrintRealExpression::CPrintRealExpression() : input(0.0f), message(::NRadEngine::kEmptySymbol) {}

namespace NRadEngine {
void CPrintRealExpression::operator()(CPrintRealExpression::SOutput &output, SScriptThread &context) const
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s %f", message.String(), input); } while (0);
    output.output = input;
}
}
