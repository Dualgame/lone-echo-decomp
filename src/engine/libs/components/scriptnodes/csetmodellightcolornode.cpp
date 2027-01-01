#include "components/cmodelcs.h"
#include "engine/libs/components/scriptnodes/csetmodellightcolornode.h"
#include "engine/libs/components/ccomponenthandle.h"
void NRadEngine::CSetModelLightColorNode::Enter(const ::NRadEngine::SSetModelLightColorNodeData &) {}

void NRadEngine::CSetModelLightColorNode::Exit(const ::NRadEngine::SSetModelLightColorNodeData &) {}

namespace NRadEngine {
unsigned int CSetModelLightColorNode::Update(const SSetModelLightColorNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetLightColor(handle.Component(), data.light, C3Vector(data.r, data.g, data.b), data.hex);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetModelLightColorNode couldn't find actor %s, model %s", data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
