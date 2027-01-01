#include "game/r14/r14components/r14scriptnodes/cr14primaryobjectivebyindexexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { const char *TranslateText(const char *); }
namespace NRadEngine { namespace NRadGame {
void CR14PrimaryObjectiveByIndexExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ObjectiveTrackerCS> objtracker;
    objtracker.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!objtracker.Valid()) {
        do {
            CFixedStringT<256> actorname_(RAD_SYM("player").String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14PrimaryObjectiveByIndexExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("R14ObjectiveTracker").String());
            } while (0);
        } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *objtrackercs = objtracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    CR14ObjectiveTrackerCS::SExpressionData exprdata;
    objtrackercs->FillArmComputerPrimaryByIndexExpression(exprdata, primaryindex);
    output.name = exprdata.name;
    output.title = TranslateText(exprdata.title);
    output.description = TranslateText(exprdata.description);
    output.numsecondaries = exprdata.numsecondaries;
    output.complete = exprdata.complete != 0;
    output.shown = exprdata.active != 0;
    output.markervisible = exprdata.markervisible != 0;
    output.uiviewed = exprdata.uiviewed != 0;
    output.uivisible = exprdata.uivisible != 0;
    output.completedependenciescomplete = exprdata.completedependenciescomplete != 0;
    output.markerposition = exprdata.markerposition;
}
}}
