#include "engine/libs/components/scriptnodes/ccurrentblendervalueexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

namespace NRadEngine {
void CCurrentBlenderValueExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CAnimationCS> hanim;
    SComponentNodeUtils::ComponentHandle(context, hanim, actor, component);
    if (!hanim.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CCurrentBlenderValueExpression can't find actor '%s' with animation component '%s'", actor.String(), component.String()); } while (0);
        return;
    }
    CAnimationCS::MT *cs = hanim.ComponentSystem<CAnimationCS>();
    if (cs)
        output.output = cs->BlenderValue(hanim.Component(), blendername);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CCurrentBlendedValueExpression couldn't find valid AnimationCS on actor %s, component %s", actor.String(), component.String()); } while (0);
}
}
