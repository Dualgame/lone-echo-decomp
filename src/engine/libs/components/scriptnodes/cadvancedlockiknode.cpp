#include "engine/libs/components/scriptnodes/cadvancedlockiknode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/logging/writelog.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CAdvancedLockIKNode::CAdvancedLockIKNode() {}

namespace NRadEngine {
void CAdvancedLockIKNode::Enter(const SAdvancedLockIKNodeData &data) {
    ComponentHandle(ik, data.actorname, data.componentname);
    if (!ik.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "AdvancedLockIKNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String()); } while (0);
        return;
    }
    CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
    const unsigned int enable = data.enable;
    for (unsigned __int64 i = 0; i < data.jointentries.Used(); ++i) {
        const SAdvancedLockIKJointData &joint = data.jointentries[i];
        ikcs->DeferredSetIKLocked(ik.Component(), joint.name, joint.evaluatorname, data.blendtime, enable ? joint.posweight : 0.0f, enable ? joint.oriweight : 0.0f, enable);
    }
}
}

void NRadEngine::CAdvancedLockIKNode::Exit(const ::NRadEngine::SAdvancedLockIKNodeData &) {}
__int64 NRadEngine::CAdvancedLockIKNode::Update(const ::NRadEngine::SAdvancedLockIKNodeData &) { return 0; }
