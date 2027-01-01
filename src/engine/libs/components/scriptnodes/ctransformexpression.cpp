#include "engine/libs/components/scriptnodes/ctransformexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CTransformExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CTransformCS> hxf;
    SComponentNodeUtils::ComponentHandle(context, hxf, actor, component);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "Transform", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    const CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    CTransfQ xf = xfcs->LocalTransform(hxf.Component());
    C3Vector nuscale = xfcs->LocalNonUniformScale(hxf.Component());
    if (space == eTransformLevelSpace) {
        const CTransfQ ptolvl = xfcs->ComputeParentToLevelTransfQ(hxf.Component());
        xf.Append(ptolvl);
        nuscale *= ptolvl.S();
    } else if (space == eTransformWorldSpace) {
        const CTransfQ ptow = xfcs->ComputeParentToWorldTransfQ(hxf.Component());
        xf.Append(ptow);
        nuscale *= ptow.S();
    } else if (space != eTransformParentSpace) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Transform encountered an unrecognized coordinate space\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context.script->name.String(), context.currentnode, space);
        } while (0);
    }
    output.position = xf.T();
    output.rotation = xf.R();
    output.scale = nuscale;
    output.right = xf.R().LeftMultUnitX();
    output.up = xf.R().LeftMultUnitY();
    output.forward = xf.R().LeftMultUnitZ();
}
}
