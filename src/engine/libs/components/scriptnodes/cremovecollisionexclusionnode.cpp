#include "engine/libs/components/scriptnodes/cremovecollisionexclusionnode.h"
#include "engine/libs/components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CRemoveCollisionExclusionNode::CRemoveCollisionExclusionNode() {}
namespace NRadEngine {
void CRemoveCollisionExclusionNode::Enter(const SRemoveCollisionExclusionNodeData &data) {
    CComponentHandle<CPhysicsCS> hphys;
    CComponentHandle<CPhysicsCS> hother;
    ComponentHandle(hphys, data.actornodeid, data.component);
    if (!hphys.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actornodeid.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CRemoveCollisionExclusionNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    ComponentHandle(hother, data.otheractornodeid, data.othercomponent);
    if (!hother.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.otheractornodeid.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CRemoveCollisionExclusionNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.othercomponent.String());
            } while (0);
        } while (0);
        return;
    }
    hphys.ComponentSystem<CPhysicsCS>()->DeferredRemoveCollisionExclusionRecord(hphys.Component(), hother);
}
}

void NRadEngine::CRemoveCollisionExclusionNode::Exit(const ::NRadEngine::SRemoveCollisionExclusionNodeData &) {}
__int64 NRadEngine::CRemoveCollisionExclusionNode::Update(const ::NRadEngine::SRemoveCollisionExclusionNodeData &) { return 0; }
