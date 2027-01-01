#include "game/r14/r14components/r14scriptnodes/cr14isfiringscanneratactorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsFiringScannerAtActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CR14ScanningToolCS> ch;
    SComponentNodeUtils::ComponentHandle(context, ch, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CComponentHandle<CPhysicsCS> phcomp;
    SComponentNodeUtils::ComponentHandle(context, phcomp, actor, kEmptySymbol);
    if (!phcomp.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsFiringScannerAtActorExpression couldn't find CPhysicsCS on actor %s",
                                actor.String());
        } while (0);
        return;
    }
    CncaGameSpace::MT *gsmt = phcomp.GamespaceMT();
    const SActorGUID sactorguid(gsmt->LevelName(), phcomp.Actor());
    if (ch.Valid()) {
        CR14ScanningToolCS::MT *scs = ch.ComponentSystem<CR14ScanningToolCS>();
        if (scs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsFiringScannerAtActorExpression couldn't find valid CS");
            } while (0);
            return;
        }
        if (scs->TargetActor(ch.Component()) == sactorguid && !scs->Scanned(ch.Component()) && scs->Scanning(ch.Component()))
            output.output = 1.0f;
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsFiringScannerAtActorExpression couldn't find valid component on actor %s",
                                actor.String());
        } while (0);
    }
}
}}
