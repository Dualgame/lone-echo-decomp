#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/scriptnodes/caddcollisionexclusionnode.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CAddCollisionExclusionNode::CAddCollisionExclusionNode() {}

namespace NRadEngine {
void CAddCollisionExclusionNode::Enter(const SAddCollisionExclusionNodeData &data) {
    CComponentHandle<CPhysicsCS> hphys;
    CComponentHandle<CPhysicsCS> hother;
    ComponentHandle(hphys, data.actornodeid, data.component);
    if (!hphys.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actornodeid.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CAddCollisionExclusionNode", context->currentnode,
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
                                    context->script->name.String(), "CAddCollisionExclusionNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.othercomponent.String());
            } while (0);
        } while (0);
        return;
    }
    hphys.ComponentSystem<CPhysicsCS>()->DeferredAddCollisionExclusionRecord(hphys.Component(), hother, data.recoverable, data.distance);
}
}

void NRadEngine::CAddCollisionExclusionNode::Exit(const ::NRadEngine::SAddCollisionExclusionNodeData &) {}
__int64 NRadEngine::CAddCollisionExclusionNode::Update(const ::NRadEngine::SAddCollisionExclusionNodeData &) { return 0; }
