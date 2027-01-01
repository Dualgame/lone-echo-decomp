#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuiswatchcountexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetUISwatchCountExpression::operator()(SOutput &output, SScriptThread &context) const {
    if (category == kEmptySymbol) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetUISwatchCount has an invalid category ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context.script->name.String(), context.currentnode); } while (0);
        output.count = 0;
        return;
    }
    const CR14NetGameMT *net = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (net->IsDedicated()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetUISwatchCount attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context.script->name.String(), context.currentnode); } while (0);
        output.count = 0;
        return;
    }
    output.count = (int)net->UISwatchCount(category);
}
}}
