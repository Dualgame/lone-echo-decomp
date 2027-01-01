#include "engine/libs/components/scriptnodes/csetmodeloffsetrotationnode.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/essentials/cmemorycontext.h"
void NRadEngine::CSetModelOffsetRotationNode::Enter(const ::NRadEngine::SSetModelOffsetRotationNodeData &) {}

void NRadEngine::CSetModelOffsetRotationNode::Exit(const ::NRadEngine::SSetModelOffsetRotationNodeData &) {}
namespace NRadEngine {
unsigned int CSetModelOffsetRotationNode::Update(const SSetModelOffsetRotationNodeData &data) {
    CComponentHandle<CModelCS> hmodel;
    ComponentHandle(hmodel, data.actor, data.model);
    if (hmodel.Valid()) {
        CModelCS::MT *models = hmodel.ComponentSystem<CModelCS>();
        CQuaternion rotation;
        rotation.FromEulerAngles(data.yaw * 0.0174532924f, data.pitch * 0.0174532924f, data.roll * 0.0174532924f);
        models->DeferredSetOffsetRotation(hmodel.Component(), rotation);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "SetModelOffsetRotationNode couldn't find actor %s, model %s", data.actor.String(), data.model.String());
        } while (0);
    return 0;
}
}
