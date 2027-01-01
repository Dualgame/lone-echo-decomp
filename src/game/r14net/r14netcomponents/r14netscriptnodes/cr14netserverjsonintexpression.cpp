#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonintexpression.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
namespace R14MP { __int64 IntSetting(CSymbol64); }
void CR14NetServerJsonIntExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.value = R14MP::IntSetting(name);
}
}}
