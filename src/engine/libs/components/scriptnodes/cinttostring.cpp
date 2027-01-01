#include "engine/libs/components/scriptnodes/cinttostring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CIntToString::operator()(SOutput &output, SScriptThread &context) const {
    if (numleadingzeros > 0) {
        CFixedStringT<128> formatspecifier;
        formatspecifier.SPrintF("%%0%dd", numleadingzeros);
        output.value_out.SPrintF(formatspecifier.Ascii(), value_in);
    } else {
        output.value_out.SPrintF("%d", value_in);
    }
}
}
