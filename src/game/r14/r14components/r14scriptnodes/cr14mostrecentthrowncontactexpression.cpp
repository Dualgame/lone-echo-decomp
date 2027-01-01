#include "game/r14/r14components/r14scriptnodes/cr14mostrecentthrowncontactexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { namespace NRadGame {
void CR14MostRecentThrownContactExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ContactTrackerCS> hct;
    SComponentNodeUtils::ComponentHandle(context, hct, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hct.Valid()) {
        do {
            CFixedStringT<256> actorname_(CR14Utils::kActorIDPlayer.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14ContactTrackerCS", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("R14ContactTracker").String());
            } while (0);
        } while (0);
        return;
    }
    CR14ContactTrackerCS::MT *ctcs = hct.ComponentSystem<CR14ContactTrackerCS>();
    output.firstactorname = ctcs->MostRecentContactFirstActorName(1);
    output.firstactornodeid = ctcs->MostRecentContactFirstActorID(1);
    output.firstactorgs = ctcs->MostRecentContactFirstActorGamespace(1);
    output.secondactorname = ctcs->MostRecentContactSecondActorName(1);
    output.secondactornodeid = ctcs->MostRecentContactSecondActorID(1);
    output.secondactorgs = ctcs->MostRecentContactSecondActorGamespace(1);
    output.contactpoint = ctcs->MostRecentContactContactPoint(1);
    output.contactnormal = ctcs->MostRecentContactContactNormal(1);
    output.impactvelocity = ctcs->MostRecentContactImpactVelocity(1);
    output.closingvelocity = ctcs->MostRecentContactClosingVelocity(1);
    output.impactspeed = ctcs->MostRecentContactImpactSpeed(1);
    output.involvedactor = ctcs->MostRecentContactInvolvedActor(actor, 1);
}
}}
