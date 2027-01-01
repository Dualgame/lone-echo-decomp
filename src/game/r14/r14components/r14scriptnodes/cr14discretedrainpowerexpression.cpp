#include "game/r14/r14components/r14scriptnodes/cr14discretedrainpowerexpression.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::CR14DiscreteDrainPowerExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14DiscreteDrainPowerExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PowerCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14PowerCS::MT *system = comphandle.ComponentSystem<CR14PowerCS>();
        SCompactPoolHandle handle = comphandle.Component();
        output.output = system->DiscreteDrain(handle) ? 1.0f : 0.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DiscreteDrainPowerExpression couldn't find actor '%s', component '%s'", actor.String(), component.String()); } while (0);
    }
}
}}
