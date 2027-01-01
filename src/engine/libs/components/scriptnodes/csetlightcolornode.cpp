#include "engine/libs/components/scriptnodes/csetlightcolornode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/clightcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetLightColorNode::CSetLightColorNode() {}
void NRadEngine::CSetLightColorNode::Enter(const ::NRadEngine::SSetLightColorNodeData &) {}

void NRadEngine::CSetLightColorNode::Exit(const ::NRadEngine::SSetLightColorNodeData &) {}

namespace NRadEngine {
unsigned int CSetLightColorNode::Update(const SSetLightColorNodeData &data)
{
    CComponentHandle<CLightCS> handle;
    ComponentHandle(handle, data.actor, data.light);
    if (handle.Valid()) {
        CLightCS::MT *cs = handle.ComponentSystem<CLightCS>();
        cs->DeferredSetColor(handle.Component(), data.red, data.green, data.blue);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightOffsetNode couldn't find actor %s, light %s", data.actor.String(), data.light.String()); } while (0);
    return 0;
}
}
