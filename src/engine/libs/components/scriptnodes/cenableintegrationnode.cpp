#include "engine/libs/components/scriptnodes/cenableintegrationnode.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
void CEnableIntegrationNode::Enter(const SEnableIntegrationNodeData &data) {
    CComponentHandle<CPhysicsCS> hphysics;
    ComponentHandle(hphysics, data.actor, kEmptySymbol);
    if (hphysics.Valid()) {
        CPhysicsCS::MT *physics = hphysics.ComponentSystem<CPhysicsCS>();
        physics->DeferredEnableIntegration(hphysics.Component(), data.enable);
    } else
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableIntegrationNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CSymbol64(RAD_SYM("CPhysicsCS")).String());
            } while (0);
        } while (0);
}
}

void NRadEngine::CEnableIntegrationNode::Exit(const ::NRadEngine::SEnableIntegrationNodeData &) {}
unsigned int NRadEngine::CEnableIntegrationNode::Update(const ::NRadEngine::SEnableIntegrationNodeData &) { return 0; }
