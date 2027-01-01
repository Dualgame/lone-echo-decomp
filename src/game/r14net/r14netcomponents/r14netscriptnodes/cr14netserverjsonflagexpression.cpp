#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonflagexpression.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
namespace R14MP { __int64 FlagSetting(CSymbol64); }
void CR14NetServerJsonFlagExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.value = R14MP::FlagSetting(name) ? true : false;
}
}}
