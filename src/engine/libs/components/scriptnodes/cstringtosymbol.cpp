#include "engine/libs/components/scriptnodes/cstringtosymbol.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CStringToSymbol::operator()(SOutput &output, SScriptThread &context) const {
    output.value_out = value_in.ToSymbol(1, 0);
}
}
