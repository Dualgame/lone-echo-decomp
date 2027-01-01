#include "engine/libs/components/scriptnodes/cjointscaleexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
void CJointScaleExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.x = output.y = output.z = 1.0f;
    CComponentHandle<CAnimationCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (!comphandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CJointScaleExpression couldn't find anim component '%s' on actor '%s'", component.String(), actor.String()); } while (0);
        return;
    }
    CAnimationCS::MT *animcs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CAnimationCS>();
    RAD_ASSERT(animcs != nullptr);
    const unsigned int jointidx = animcs->JointIndex(comphandle.Component(), jointname);
    if (jointidx == 0xffffffff) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CJointScaleExpression couldn't find joint '%s'", jointname.String()); } while (0);
        return;
    }
    const CTransfQS joint = animcs->JointTransfQS(comphandle.Component(), jointidx);
    output.x = joint.S().x;
    output.y = joint.S().y;
    output.z = joint.S().z;
}
}
