#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/scriptnodes/csimpleanimationrealexpression.h"
#include "components/canimationcs.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CSimpleAnimationRealExpression::operator()(SOutput &output, SScriptThread &context) const
{
    output.output = 0.0f;
    CComponentHandle<CAnimationCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (!comphandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CSimpleAnimationRealExpression couldn't find anim component '%s' on actor '%s'", component.String(), actor.String()); } while (0);
        return;
    }
    CAnimationCS::MT *animcs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CAnimationCS>();
    unsigned int index = animcs->SimpleRealIndex(comphandle.Component(), nodename, attributename);
    if (index == -1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CSimpleAnimationRealExpression couldn't find channel '%s:%s'", nodename.String(), attributename.String()); } while (0);
        return;
    }
    output.output = animcs->SimpleReal(comphandle.Component(), index);
}
}
