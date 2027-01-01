#include "engine/libs/components/scriptnodes/csetphysicsprioritynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetPhysicsPriorityNode::CSetPhysicsPriorityNode() {}

namespace NRadEngine {
void CSetPhysicsPriorityNode::Enter(const SSetPhysicsPriorityNodeData &data)
{
    CComponentHandle<CPhysicsCS> handle;
    ComponentHandle(handle, data.actor, data.component);
    if (!handle.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "SetPhysicsPriorityNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    else {
        CPhysicsCS::MT *cs = handle.ComponentSystem<CPhysicsCS>();
        cs->DeferredSetPriority(handle.Component(), data.priority);
    }
}
}

void NRadEngine::CSetPhysicsPriorityNode::Exit(const ::NRadEngine::SSetPhysicsPriorityNodeData &) {}
unsigned int NRadEngine::CSetPhysicsPriorityNode::Update(const ::NRadEngine::SSetPhysicsPriorityNodeData &) { return 0; }
