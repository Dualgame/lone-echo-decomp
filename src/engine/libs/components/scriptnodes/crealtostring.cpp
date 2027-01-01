#include "engine/libs/components/scriptnodes/crealtostring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CRealToString::operator()(SOutput &output, SScriptThread &context) const {
    if (precision == -1) {
        output.value_out.SPrintF("%f", value_in);
    } else {
        CFixedStringT<16> format;
        if (minimumcharacters == -1)
            format.SPrintF("%%.%df", precision);
        else
            format.SPrintF("%%%d.%df", minimumcharacters, precision);
        output.value_out.SPrintF(format.Ascii(), value_in);
    }
}
}
