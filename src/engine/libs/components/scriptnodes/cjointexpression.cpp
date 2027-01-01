#include "engine/libs/components/scriptnodes/cjointexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CJointExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CModelCS> hm;
    SComponentNodeUtils::ComponentHandle(context, hm, actor, component);
    if (!hm.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CJointExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    const CModelCS::MT *mcs = hm.ComponentSystem<CModelCS>();
    const unsigned int jntidx = mcs->JointIndex(hm.Component(), jointname);
    if (jntidx == -1) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Joint '%s' not found for JointExpression on actor '%s' with component '%s'", jointname.String(), actor.String(), component.String());
        } while (0);
        return;
    }
    const CTransfQ xf = mcs->ComputeJointToWorldTransfQ(hm.Component(), jntidx);
    output.position = xf.T();
    xf.R().ToEulerAngles(output.rotation.y, output.rotation.x, output.rotation.z);
    output.scale = mcs->JointScale(hm.Component(), jntidx);
    output.right = xf.R().LeftMultUnitX();
    output.up = xf.R().LeftMultUnitY();
    output.forward = xf.R().LeftMultUnitZ();
    output.rotation.x *= 57.2957802f;
    output.rotation.y *= 57.2957802f;
    output.rotation.z *= 57.2957802f;
}
}
