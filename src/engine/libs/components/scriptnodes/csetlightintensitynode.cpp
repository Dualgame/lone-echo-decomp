#include "engine/libs/components/scriptnodes/csetlightintensitynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/clightcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetLightIntensityNode::CSetLightIntensityNode() {}
void NRadEngine::CSetLightIntensityNode::Enter(const ::NRadEngine::SSetLightIntensityNodeData &) {}

void NRadEngine::CSetLightIntensityNode::Exit(const ::NRadEngine::SSetLightIntensityNodeData &) {}

namespace NRadEngine {
unsigned int CSetLightIntensityNode::Update(const SSetLightIntensityNodeData &data)
{
    CComponentHandle<CLightCS> handle;
    ComponentHandle(handle, data.actor, data.light);
    if (handle.Valid()) {
        CLightCS::MT *cs = handle.ComponentSystem<CLightCS>();
        cs->DeferredSetIntensity(handle.Component(), data.intensity);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightIntensityNode couldn't find actor %s, light %s", data.actor.String(), data.light.String()); } while (0);
    return 0;
}
}
