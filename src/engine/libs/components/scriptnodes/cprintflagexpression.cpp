#include "engine/libs/components/scriptnodes/cprintflagexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CPrintFlagExpression::operator()(SOutput &output, SScriptThread &context) const {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s %s", message.String(), input ? "TRUE" : "FALSE"); } while (0);
    output.output = input;
}
}
