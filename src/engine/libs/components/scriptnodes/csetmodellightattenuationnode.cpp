#include "engine/libs/components/scriptnodes/csetmodellightattenuationnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"
void NRadEngine::CSetModelLightAttenuationNode::Enter(const ::NRadEngine::SSetModelLightAttenuationNodeData &) {}

void NRadEngine::CSetModelLightAttenuationNode::Exit(const ::NRadEngine::SSetModelLightAttenuationNodeData &) {}

namespace NRadEngine {
unsigned int CSetModelLightAttenuationNode::Update(const SSetModelLightAttenuationNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetLightAttenuation(handle.Component(), data.light, data.attenuation, data.hex);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetModelLightAttenuationNode couldn't find actor %s, model %s", data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
