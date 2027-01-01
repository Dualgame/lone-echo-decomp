#include "engine/libs/components/scriptnodes/csetphysicsbodymodenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetPhysicsBodyModeNode::CSetPhysicsBodyModeNode() {}

namespace NRadEngine {
void CSetPhysicsBodyModeNode::Enter(const SSetPhysicsBodyModeNodeData &data)
{
    CComponentHandle<CPhysicsCS> handle;
    ComponentHandle(handle, data.actor, data.physics);
    if (!handle.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "PhysicsBodyModeNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.physics.String());
            } while (0);
        } while (0);
    else {
        CPhysicsCS::MT *cs = handle.ComponentSystem<CPhysicsCS>();
        switch (data.mode) {
        case 0:
            cs->DeferredSetStaticMode(handle.Component());
            break;
        case 1:
            cs->DeferredSetDynamicMode(handle.Component());
            break;
        }
    }
}
}

void NRadEngine::CSetPhysicsBodyModeNode::Exit(const ::NRadEngine::SSetPhysicsBodyModeNodeData &) {}
unsigned int NRadEngine::CSetPhysicsBodyModeNode::Update(const ::NRadEngine::SSetPhysicsBodyModeNodeData &) { return 0; }
