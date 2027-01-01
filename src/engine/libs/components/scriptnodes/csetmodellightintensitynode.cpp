#include "engine/libs/components/scriptnodes/csetmodellightintensitynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"
void NRadEngine::CSetModelLightIntensityNode::Enter(const ::NRadEngine::SSetModelLightIntensityNodeData &) {}

void NRadEngine::CSetModelLightIntensityNode::Exit(const ::NRadEngine::SSetModelLightIntensityNodeData &) {}

namespace NRadEngine {
unsigned int CSetModelLightIntensityNode::Update(const SSetModelLightIntensityNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetLightIntensity(handle.Component(), data.light, data.intensity, data.hex);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetModelLightIntensityNode couldn't find actor %s, model %s", data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
