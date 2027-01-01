#include "engine/libs/components/scriptnodes/cphysicssetlocalangularvelocitynode.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/c3vector.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CPhysicsSetLocalAngularVelocityNode::CPhysicsSetLocalAngularVelocityNode() {}
namespace NRadEngine {
void CPhysicsSetLocalAngularVelocityNode::Enter(const SPhysicsSetLocalAngularVelocityNodeData &data) {
    CComponentHandle<CPhysicsCS> hphysics;
    ComponentHandle(hphysics, data.actor, data.component);
    if (!hphysics.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "PhysicsSetLocalAngularVelocity", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    const float speed = data.useradians ? data.angledegrees : 0.0174532924f * data.angledegrees;
    CPhysicsCS::MT *physcs = hphysics.ComponentSystem<CPhysicsCS>();
    physcs->DeferredSetLocalAngularVelocity(hphysics.Component(), data.axis.Normalized(), speed);
}
}

void NRadEngine::CPhysicsSetLocalAngularVelocityNode::Exit(const ::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData &) {}
unsigned int NRadEngine::CPhysicsSetLocalAngularVelocityNode::Update(const ::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData &) { return 0; }
