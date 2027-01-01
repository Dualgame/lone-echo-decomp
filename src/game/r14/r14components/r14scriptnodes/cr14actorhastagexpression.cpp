#include "game/r14/r14components/r14scriptnodes/cr14actorhastagexpression.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14ActorHasTagExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14TagCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14TagCS::MT *cs = comphandle.ComponentSystem<CR14TagCS>();
        output.output = cs->HasTag(comphandle.Component(), tag) ? true : false;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ActorHasTagExpression couldn't find valid tag component %s on actor %s", component.String(), actor.String()); } while (0);
    }
}
}}
