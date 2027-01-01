#include "game/r14/r14components/r14scriptnodes/cr14objectcollidedwithactorexpression.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kContactTrackerActor = CR14Utils::kActorIDPlayer;
void CR14ObjectCollidedWithActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CComponentHandle<CR14ContactTrackerCS> htracker;
    SComponentNodeUtils::ComponentHandle(context, htracker, kContactTrackerActor, kEmptySymbol);
    if (htracker.Valid()) {
        CR14ContactTrackerCS::MT *cs = htracker.ComponentSystem<CR14ContactTrackerCS>();
        output.output = cs->ObjectContactedActor(actor, thrownactor, usedynamics, usestatics, thrownonly) ? true : false;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ObjectCollidedWithActorExpression couldn't find valid component on actor %s", kContactTrackerActor.String()); } while (0);
    }
}
}}
