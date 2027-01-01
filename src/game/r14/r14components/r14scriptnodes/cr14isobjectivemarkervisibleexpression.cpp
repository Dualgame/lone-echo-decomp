#include "game/r14/r14components/r14scriptnodes/cr14isobjectivemarkervisibleexpression.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14IsObjectiveMarkerVisibleExpression::CR14IsObjectiveMarkerVisibleExpression() : actorname(::NRadEngine::CSymbol64((__int64)-1)), componentname(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine { namespace NRadGame {
void CR14IsObjectiveMarkerVisibleExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14IsObjectiveMarkerVisibleExpression couldn't find tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *cs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (cs->MarkerVisible(kEmptySymbol, objectiveid))
        output.output = 1.0f;
    else
        output.output = 0.0f;
}
}}
