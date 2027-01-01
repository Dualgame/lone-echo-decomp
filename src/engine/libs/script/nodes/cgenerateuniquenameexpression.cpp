#include "engine/libs/script/nodes/cgenerateuniquenameexpression.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CGenerateUniqueNameExpression::operator()(SOutput &output, SScriptThread &context) const {
    const unsigned int suffix = *(const unsigned int *)((const char *)context.script + 0x30) ^ *(const unsigned int *)((const char *)&context + 0x30) ^ *(const unsigned int *)((const char *)&context + 0x10);
    CFixedStringT<64> str;
    str.SPrintF("%.8x", suffix);
    output.output = CSymbol64::CalculateSymbolValue(str.Ascii(), prefix, 0, (unsigned __int64)-1, 1);
}
}
