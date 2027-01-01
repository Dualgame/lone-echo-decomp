#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonrealexpression.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
namespace R14MP { float RealSetting(CSymbol64); }
void CR14NetServerJsonRealExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.value = R14MP::RealSetting(name);
}
}}
