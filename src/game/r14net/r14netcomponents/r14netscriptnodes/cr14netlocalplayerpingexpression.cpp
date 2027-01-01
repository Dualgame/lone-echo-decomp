#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayerpingexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetLocalPlayerPingExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *net = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (net->IsDedicated()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetLocalPlayerPingExpression cannot be run on a dedicated server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context.script->name.String(), context.currentnode); } while (0);
        CMemory::Fill(&output, 0, sizeof(output));
        return;
    }
    output.ping = net->Ping(net->UserId());
}
}}
