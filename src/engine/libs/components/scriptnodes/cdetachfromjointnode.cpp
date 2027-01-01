#include "engine/libs/components/scriptnodes/cdetachfromjointnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDetachFromJointNode::CDetachFromJointNode() {}
namespace NRadEngine {
void CDetachFromJointNode::Enter(const SDetachFromJointNodeData &data) {
    CComponentHandle<CTransformCS> hxf;
    ComponentHandle(hxf, data.actor, data.component);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CDetachFromJointNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    CComponentHandle<CModelCS> hmodel;
    ComponentHandle(hmodel, data.modelactor, data.modelcomponent);
    if (!hmodel.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.modelactor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CDetachFromJointNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.modelcomponent.String());
            } while (0);
        } while (0);
        return;
    }
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    xfcs->DeferredDetachFromJoint(hxf.Component(), hmodel, 0);
}
}

void NRadEngine::CDetachFromJointNode::Exit(const ::NRadEngine::SDetachFromJointNodeData &) {}
unsigned int NRadEngine::CDetachFromJointNode::Update(const ::NRadEngine::SDetachFromJointNodeData &) { return 0; }
