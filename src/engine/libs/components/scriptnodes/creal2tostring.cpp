#include "engine/libs/components/scriptnodes/creal2tostring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
void CReal2ToString::operator()(SOutput &output, SScriptThread &context) const {
    output.value_out.SPrintF("(%f, %f)", value_in.x, value_in.y);
}
}
