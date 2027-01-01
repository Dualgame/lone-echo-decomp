#include "engine/libs/components/scriptnodes/clockiknode.h"

#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
void CLockIKNode::Enter(const SLockIKNodeData &data) {
    ComponentHandle(ik, data.actorname, data.componentname);
    if (!ik.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "LockIKNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String());
        } while (0);
    } else {
        CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
        for (unsigned __int64 i = 0; i < data.jointentries.Used(); ++i) {
            const SLockIKJointData &joint = data.jointentries[i];
            ikcs->DeferredSetIKLocked(ik.Component(), joint.name, joint.evaluatorname, data.blendintime, joint.posweight, joint.oriweight, 1);
        }
    }
}
}

#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
void CLockIKNode::Exit(const SLockIKNodeData &data) {
    if (ik.Valid()) {
        CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
        for (unsigned __int64 i = 0; i < data.jointentries.Used(); ++i) {
            const SLockIKJointData &joint = data.jointentries[i];
            ikcs->DeferredSetIKLocked(ik.Component(), joint.name, joint.evaluatorname, data.blendouttime, 0.0f, 0.0f, 0);
        }
    }
}
}

#include "engine/libs/essentials/csymbol64.h"

unsigned int NRadEngine::CLockIKNode::Update(const ::NRadEngine::SLockIKNodeData &) { return 0; }
