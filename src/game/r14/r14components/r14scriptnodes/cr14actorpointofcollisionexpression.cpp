#include "game/r14/r14components/r14scriptnodes/cr14actorpointofcollisionexpression.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kContactTrackerActor = CR14Utils::kActorIDPlayer;

void CR14ActorPointOfCollisionExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ContactTrackerCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, kContactTrackerActor, kEmptySymbol);
    if (comphandle.Valid()) {
        CR14ContactTrackerCS::MT *cs = comphandle.ComponentSystem<CR14ContactTrackerCS>();
        output.output = cs->GetContactPoint(actor, thrownactor);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ActorPointOfCollisionExpression couldn't find valid component on actor %s", kContactTrackerActor.String()); } while (0);
    }
}
}}
