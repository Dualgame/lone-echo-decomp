#include "engine/libs/components/scriptnodes/csetlightoffsetnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/clightcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetLightOffsetNode::CSetLightOffsetNode() {}
void NRadEngine::CSetLightOffsetNode::Enter(const ::NRadEngine::SSetLightOffsetNodeData &) {}

void NRadEngine::CSetLightOffsetNode::Exit(const ::NRadEngine::SSetLightOffsetNodeData &) {}

namespace NRadEngine {
unsigned int CSetLightOffsetNode::Update(const SSetLightOffsetNodeData &data)
{
    CComponentHandle<CLightCS> handle;
    ComponentHandle(handle, data.actor, data.light);
    if (handle.Valid()) {
        CLightCS::MT *cs = handle.ComponentSystem<CLightCS>();
        cs->DeferredSetOffset(handle.Component(), data.x, data.y, data.z);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightOffsetNode couldn't find actor %s, light %s", data.actor.String(), data.light.String()); } while (0);
    return 0;
}
}
