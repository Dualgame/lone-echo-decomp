#include "game/r14/r14components/r14scriptnodes/cr14toolactiveexpression.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14ToolActiveExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ToolAbilityCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14ToolAbilityCS::MT *cs = comphandle.ComponentSystem<CR14ToolAbilityCS>();
        output.output = cs->Active(comphandle.Component()) ? 1.0f : 0.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ToolActiveExpression couldn't find actor '%s', component '%s'", actor.String(), component.String()); } while (0);
    }
}
}}
