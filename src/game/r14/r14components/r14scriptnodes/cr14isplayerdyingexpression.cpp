#include "game/r14/r14components/r14scriptnodes/cr14isplayerdyingexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsPlayerDyingExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CR14PlayerNavCS> hnav;
    SComponentNodeUtils::ComponentHandle(context, hnav, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hnav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsPlayerDyingExpression couldn't find a valid playernav handle."); } while (0);
        return;
    }
    CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
    if (!cs) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsPlayerDyingExpression couldn't find CR14PlayerNavCS."); } while (0);
        return;
    }
    output.output = cs->IsDying(hnav.Component()) ? 1.0f : 0.0f;
}
}}
