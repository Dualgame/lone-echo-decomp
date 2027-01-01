#include "engine/libs/components/scriptnodes/csymbolconcatexpression.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CSymbolConcatExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.value_out = CSymbol64::Append(value_l, value_r.Ascii(), 1);
}
}
