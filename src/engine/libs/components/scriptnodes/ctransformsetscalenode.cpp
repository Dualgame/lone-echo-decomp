#include "engine/libs/components/scriptnodes/ctransformsetscalenode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
void NRadEngine::CTransformSetScaleNode::Enter(const ::NRadEngine::STransformSetScaleNodeData &) {}

void NRadEngine::CTransformSetScaleNode::Exit(const ::NRadEngine::STransformSetScaleNodeData &) {}
namespace NRadEngine {
unsigned int CTransformSetScaleNode::Update(const STransformSetScaleNodeData &data) {
    CComponentHandle<CTransformCS> hxf;
    ComponentHandle(hxf, data.actor, data.transform);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "TransformSetScale", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.transform.String());
            } while (0);
        } while (0);
        return 0;
    }
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    C3Vector scale = data.nonuniform ? data.nuscale : C3Vector(data.scale);
    if (data.space == eTransformLevelSpace) {
        scale *= xfcs->ComputeLevelToParentTransfQ(hxf.Component()).S();
    } else if (data.space == eTransformWorldSpace) {
        scale *= xfcs->ComputeWorldToParentTransfQ(hxf.Component()).S();
    } else if (data.space != eTransformParentSpace) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "TransformSetScale encountered an unrecognized coordinate space\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context->script->name.String(), context->currentnode, data.space);
        } while (0);
    }
    xfcs->DeferredSetLocalScale(hxf.Component(), scale);
    return 0;
}
}
