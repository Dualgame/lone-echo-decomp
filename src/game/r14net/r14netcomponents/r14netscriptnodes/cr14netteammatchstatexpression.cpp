#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netteammatchstatexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/json/json.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include "game/r14net/r14netgame/cr14netgame.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetTeamMatchStatExpression::operator()(SOutput &output, SScriptThread &context) const {
    CMemory::Zero(&output, sizeof(output));

    if (statname == kEmptySymbol) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetTeamMatchStatExpression has an invalid stat name ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context.script->name.String(), context.currentnode); } while (0);
        return;
    }

    const CR14NetGameMT *net = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();

    if (teamid >= 2)
        return;

    const SR14NetMatchStats &stats = net->TeamMatchStats(teamid);

    CGameStats::EType type = stats.TypeOf(statname);
    if (type == 2) {
        output.realval = stats.AsReal(statname, 0.0f);
    } else if (type == 1) {
        output.intval = stats.AsInt(statname, 0);
    } else if (type == 0) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetTeamMatchStatExpression stat %s does not exist ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            statname.String(), context.script->name.String(), context.currentnode); } while (0);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "~ R14NetTeamMatchStatExpression unknown type %u for stat %s ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            type, statname.String(), context.script->name.String(), context.currentnode); } while (0);
    }
}
}}
