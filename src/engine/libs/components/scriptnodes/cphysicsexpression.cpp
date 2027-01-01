#include "engine/libs/components/scriptnodes/cphysicsexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CPhysicsExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CPhysicsCS> hph;
    SComponentNodeUtils::ComponentHandle(context, hph, actor, component);
    if (!hph.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CPhysicsExpression - Physics", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    CComponentHandle<CTransformCS> hxf;
    SComponentNodeUtils::ComponentHandle(context, hxf, actor, tfcomponent);
    RAD_ASSERT(hxf.Valid());
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CPhysicsExpression - Transform", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), tfcomponent.String());
            } while (0);
        } while (0);
        return;
    }
    const CPhysicsCS::MT *physics = hph.ComponentSystem<CPhysicsCS>();
    const CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    output.isstatic = physics->Static(hph.Component()) != 0;
    output.dynamic = physics->Dynamic(hph.Component()) != 0;
    output.integrates = physics->IntegrationEnabled(hph.Component()) != 0;
    output.anywarppending = CPhysicsCS::AnyWarpPending(gs) != 0;
    output.mass = physics->Mass(hph.Component());
    output.priority = physics->Priority(hph.Component());
    output.linearvelocity = physics->LocalVelocity(hph.Component());
    output.angularvelocity = physics->LocalAngularVelocity(hph.Component());
    if (space == eTransformLevelSpace) {
        const CTransfQ ptolvl = xfcs->ComputeParentToLevelTransfQ(hxf.Component());
        output.linearvelocity = output.linearvelocity * ptolvl.R();
        output.angularvelocity = output.angularvelocity * ptolvl.R();
    } else if (space == eTransformWorldSpace) {
        const CTransfQ ptow = xfcs->ComputeParentToWorldTransfQ(hxf.Component());
        output.linearvelocity = output.linearvelocity * ptow.R();
        output.angularvelocity = output.angularvelocity * ptow.R();
    } else if (space != eTransformParentSpace) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Transform encountered an unrecognized coordinate space\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context.script->name.String(), context.currentnode, space);
        } while (0);
    }
    if (angvelrep == 0) {
        CQuaternion w;
        w.FromAngleAxis(output.angularvelocity);
        w.ToEulerAngles(output.angularvelocity.y, output.angularvelocity.x, output.angularvelocity.z);
    }
}
}
