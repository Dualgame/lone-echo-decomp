#include "engine/libs/essentials/cmemory.h"
#include "game/r14net/r14netcommon/sr14netprofilestats.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayerprofilestatexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetPlayerProfileStatExpression::operator()(SOutput &output, SScriptThread &context) const {
CMemory::Fill(&output, 0, sizeof(output));
if (statname == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayerProfileStatExpression has an invalid stat name ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context.script->name.String(), context.currentnode); } while (0);
return;
}
CR14NetGameMT *netgame = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayerProfileStatExpression cannot be run on a dedicated server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context.script->name.String(), context.currentnode); } while (0);
return;
}
SR14NetUserId userid(useridsym);
const SR14NetProfileStats *stats = netgame->ProfileStatsForUserMT(userid);
if (!stats) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayerProfileStatExpression no stats for user slot %hu ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        userid.slotidx, context.script->name.String(), context.currentnode); } while (0);
return;
}
const CGameStats::EType type = stats->TypeOf(statname);
if (type == 2) {
    output.realval = stats->AsReal(statname, 0.0f);
} else if (type == 1) {
    output.intval = stats->AsInt(statname, 0);
} else if (type == 0) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayerProfileStatExpression stat %s does not exist ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        statname.String(), context.script->name.String(), context.currentnode); } while (0);
} else {
do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "~ R14NetPlayerProfileStatExpression unknown type %u for stat %s ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        type, statname.String(), context.script->name.String(), context.currentnode); } while (0);
}
}
}}
