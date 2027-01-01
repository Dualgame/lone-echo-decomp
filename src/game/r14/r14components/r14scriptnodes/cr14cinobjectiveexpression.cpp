#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveexpression.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14CinObjectiveExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveExpression couldn't find tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *cs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    CR14ObjectiveTrackerCS::SCinExpressionData data;
    cs->FillCinExpression(data, objectivename);
    output.complete = data.complete ? true : false;
    output.playing = data.playing ? true : false;
    output.everplayed = data.everplayed ? true : false;
    output.interrupting = data.interrupting ? true : false;
}
}}
