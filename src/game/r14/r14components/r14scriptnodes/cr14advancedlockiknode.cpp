#include "game/r14/r14components/r14scriptnodes/cr14advancedlockiknode.h"
#include "engine/libs/components/cikcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14AdvancedLockIKNode::Enter(const SR14AdvancedLockIKNodeData &data) {
    ComponentHandle(ik, data.actorname, data.componentname);
    if (!ik.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14AdvancedLockIKNode couldn't find actor %s, comp %s",
                                data.actorname.String(), data.componentname.String());
        } while (0);
        return;
    }
    CIKCS::MT *ikcs = ik.ComponentSystem<CIKCS>();
    const unsigned int enable = data.enable;
    ikcs->DeferredSetIKLocked(ik.Component(), data.lh.controlname, data.lh.evaluatorname, data.blendtime, enable ? data.lh.posweight : 0.0f,
                              enable ? data.lh.oriweight : 0.0f, enable);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rh.controlname, data.rh.evaluatorname, data.blendtime, enable ? data.rh.posweight : 0.0f,
                              enable ? data.rh.oriweight : 0.0f, enable);
    ikcs->DeferredSetIKLocked(ik.Component(), data.lf.controlname, data.lf.evaluatorname, data.blendtime, enable ? data.lf.posweight : 0.0f,
                              enable ? data.lf.oriweight : 0.0f, enable);
    ikcs->DeferredSetIKLocked(ik.Component(), data.rf.controlname, data.rf.evaluatorname, data.blendtime, enable ? data.rf.posweight : 0.0f,
                              enable ? data.rf.oriweight : 0.0f, enable);
}
}}

#include "engine/libs/essentials/csymbol64.h"

void NRadEngine::NRadGame::CR14AdvancedLockIKNode::Exit(const ::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData &) {}
__int64 NRadEngine::NRadGame::CR14AdvancedLockIKNode::Update(const ::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData &) { return 0; }
