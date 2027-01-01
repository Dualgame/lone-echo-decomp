#include "engine/libs/components/scriptnodes/ctransformsetpositionnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
void NRadEngine::CTransformSetPositionNode::Enter(const ::NRadEngine::STransformSetPositionNodeData &) {}

void NRadEngine::CTransformSetPositionNode::Exit(const ::NRadEngine::STransformSetPositionNodeData &) {}
namespace NRadEngine {
unsigned int CTransformSetPositionNode::Update(const STransformSetPositionNodeData &data) {
    CComponentHandle<CTransformCS> hxf;
    ComponentHandle(hxf, data.actor, data.transform);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "TransformSetPosition", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.transform.String());
            } while (0);
        } while (0);
        return 0;
    }
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    C3Vector position = data.position;
    if (data.space == eTransformLevelSpace) {
        position = position * xfcs->ComputeLevelToParentTransfQ(hxf.Component());
    } else if (data.space == eTransformWorldSpace) {
        position = position * xfcs->ComputeWorldToParentTransfQ(hxf.Component());
    } else if (data.space != eTransformParentSpace) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "TransformSetPosition encountered an unrecognized coordinate space\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context->script->name.String(), context->currentnode, data.space);
        } while (0);
    }
    xfcs->DeferredSetLocalPosition(hxf.Component(), position);
    return 0;
}
}
