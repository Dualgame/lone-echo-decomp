#include "engine/libs/components/scriptnodes/csetlightattenuationnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/clightcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetLightAttenuationNode::CSetLightAttenuationNode() {}
void NRadEngine::CSetLightAttenuationNode::Enter(const ::NRadEngine::SSetLightAttenuationNodeData &) {}

void NRadEngine::CSetLightAttenuationNode::Exit(const ::NRadEngine::SSetLightAttenuationNodeData &) {}

namespace NRadEngine {
unsigned int CSetLightAttenuationNode::Update(const SSetLightAttenuationNodeData &data)
{
    CComponentHandle<CLightCS> handle;
    ComponentHandle(handle, data.actor, data.light);
    if (handle.Valid()) {
        CLightCS::MT *cs = handle.ComponentSystem<CLightCS>();
        cs->DeferredSetAttenuation(handle.Component(), data.atten);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightAttenuationNode couldn't find actor %s, light %s", data.actor.String(), data.light.String()); } while (0);
    return 0;
}
}
