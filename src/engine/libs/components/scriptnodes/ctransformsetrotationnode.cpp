#include "engine/libs/components/scriptnodes/ctransformsetrotationnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
void NRadEngine::CTransformSetRotationNode::Enter(const ::NRadEngine::STransformSetRotationNodeData &) {}

void NRadEngine::CTransformSetRotationNode::Exit(const ::NRadEngine::STransformSetRotationNodeData &) {}
namespace NRadEngine {
unsigned int CTransformSetRotationNode::Update(const STransformSetRotationNodeData &data) {
    CComponentHandle<CTransformCS> hxf;
    ComponentHandle(hxf, data.actor, data.transform);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "TransformSetRotation", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.transform.String());
            } while (0);
        } while (0);
        return 0;
    }
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    CQuaternion r;
    if (data.mode == 0) {
        r.FromEulerAngles(data.yaw * 0.0174532924f, data.pitch * 0.0174532924f, data.roll * 0.0174532924f);
    } else if (data.mode == 1) {
        C3Vector axis = C3Vector::unity;
        if (data.axis.Mag() > 1.1920929e-07f)
            axis = data.axis.Normalized();
        r.FromAngleAxis(data.angle * 0.0174532924f, axis);
    } else if (data.mode == 2) {
        r = CQuaternion(data.rotation);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "TransformSetRotation encountered an unrecognized mode\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context->script->name.String(), context->currentnode, data.mode);
        } while (0);
    }
    if (data.space == eTransformLevelSpace) {
        r = xfcs->ComputeLevelToParentTransfQ(hxf.Component()).R() * r;
    } else if (data.space == eTransformWorldSpace) {
        r = xfcs->ComputeWorldToParentTransfQ(hxf.Component()).R() * r;
    } else if (data.space != eTransformParentSpace) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "TransformSetRotation encountered an unrecognized coordinate space\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context->script->name.String(), context->currentnode, data.space);
        } while (0);
    }
    xfcs->DeferredSetLocalRotation(hxf.Component(), r);
    return 0;
}
}
