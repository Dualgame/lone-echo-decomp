#include "engine/libs/components/canimationcs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/components/scriptnodes/cjointsetrotationnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CJointSetRotationNode::CJointSetRotationNode() {}
namespace NRadEngine {
void CJointSetRotationNode::Enter(const SJointSetRotationNodeData &data) {
    CComponentHandle<CAnimationCS> hanim;
    ComponentHandle(hanim, data.actorname, data.componentname);
    if (!hanim.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CJointSetRotationNode couldn't find CAnimationCS.");
        } while (0);
        return;
    }
    CAnimationCS::MT *animcs = hanim.ComponentSystem<CAnimationCS>();
    CQuaternion rotation;
    if (data.mode == 0) {
        rotation.FromEulerAngles(data.orientation.y * 0.0174532924f, data.orientation.x * 0.0174532924f, data.orientation.z * 0.0174532924f);
        rotation.Normalize();
    } else {
        C3Vector axis = C3Vector::zero;
        const float mag = data.axis.Mag();
        if (mag > 1.1920929e-07f)
            axis = data.axis.Normalized();
        rotation.FromAngleAxis(data.angle * 0.0174532924f, axis);
    }
    const CTransfQS jointxf = animcs->JointTransfQS(hanim.Component(), data.jointname);
    const CTransfQ xf(jointxf.T(), rotation);
    if (data.applytochildren)
        animcs->DeferredSetJointAndChildren(hanim.Component(), data.jointname, xf);
    else
        animcs->DeferredSetJoint(hanim.Component(), data.jointname, xf);
}
}

void NRadEngine::CJointSetRotationNode::Exit(const ::NRadEngine::SJointSetRotationNodeData &) {}
__int64 NRadEngine::CJointSetRotationNode::Update(const ::NRadEngine::SJointSetRotationNodeData &) { return 0; }
