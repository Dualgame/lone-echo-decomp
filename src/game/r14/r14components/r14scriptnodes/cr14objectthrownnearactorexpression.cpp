#include "game/r14/r14components/r14scriptnodes/cr14objectthrownnearactorexpression.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine {
namespace NRadGame {
static const CSymbol64 kContactTrackerActor = CR14Utils::kActorIDPlayer;
}
void NRadGame::CR14ObjectThrownNearActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ContactTrackerCS> htracker;
    SComponentNodeUtils::ComponentHandle(context, htracker, NRadGame::kContactTrackerActor, kEmptySymbol);
    if (htracker.Valid()) {
        CR14ContactTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ContactTrackerCS>();
        CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
        output.output = trackercs->ObjectThrownNearActor(gamespace, actor, thrownactor) != 0;
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ObjectThrownNearActorExpression couldn't find valid component on actor %s", NRadGame::kContactTrackerActor.String());
        } while (0);
}
}
