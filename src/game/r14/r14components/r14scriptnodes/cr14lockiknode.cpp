#include "game/r14/r14components/r14scriptnodes/cr14lockiknode.h"
#include "engine/libs/components/cikcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14LockIKNode::Enter(const SR14LockIKNodeData &data) {
    ComponentHandle(ik, data.actorname, data.componentname);
    if (!ik.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LockIKNode couldn't find actor %s, comp %s",
                                data.actorname.String(), data.componentname.String());
        } while (0);
        return;
    }
    CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
    ikcs->DeferredSetIKLocked(ik.Component(), data.lh.controlname, data.lh.evaluatorname, data.blendintime, data.lh.posweight, data.lh.oriweight, 1);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rh.controlname, data.rh.evaluatorname, data.blendintime, data.rh.posweight, data.rh.oriweight, 1);
    ikcs->DeferredSetIKLocked(ik.Component(), data.lf.controlname, data.lf.evaluatorname, data.blendintime, data.lf.posweight, data.lf.oriweight, 1);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rf.controlname, data.rf.evaluatorname, data.blendintime, data.rf.posweight, data.rf.oriweight, 1);
}
}}

#include "engine/libs/components/cikcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14LockIKNode::Exit(const SR14LockIKNodeData &data) {
    if (!ik.Valid())
        return;
    CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
    ikcs->DeferredSetIKLocked(ik.Component(), data.lh.controlname, data.lh.evaluatorname, data.blendouttime, 0.0f, 0.0f, 0);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rh.controlname, data.rh.evaluatorname, data.blendouttime, 0.0f, 0.0f, 0);
    ikcs->DeferredSetIKLocked(ik.Component(), data.lf.controlname, data.lf.evaluatorname, data.blendouttime, 0.0f, 0.0f, 0);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rf.controlname, data.rf.evaluatorname, data.blendouttime, 0.0f, 0.0f, 0);
}
}}

#include "engine/libs/essentials/csymbol64.h"

__int64 NRadEngine::NRadGame::CR14LockIKNode::Update(const ::NRadEngine::NRadGame::SR14LockIKNodeData &) { return 0; }
