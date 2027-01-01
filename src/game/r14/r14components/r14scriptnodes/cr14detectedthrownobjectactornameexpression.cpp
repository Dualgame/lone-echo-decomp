#include "game/r14/r14components/r14scriptnodes/cr14detectedthrownobjectactornameexpression.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14DetectedThrownObjectActorNameExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ContactTrackerCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (comphandle.Valid()) {
        CR14ContactTrackerCS::MT *cs = comphandle.ComponentSystem<CR14ContactTrackerCS>();
        if (cs->GetThrownProximityActorName() == kEmptySymbol)
            output.output = cs->GetThrownProximityActorNodeID();
        else
            output.output = cs->GetThrownProximityActorName();
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DetectedThrownObjectActorNameExpression couldn't find valid component  on actor %s", CR14Utils::kActorIDPlayer.String()); } while (0);
    }
}
}}
