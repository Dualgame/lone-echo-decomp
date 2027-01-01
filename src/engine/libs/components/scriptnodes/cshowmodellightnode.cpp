#include "engine/libs/components/scriptnodes/cshowmodellightnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"
void NRadEngine::CShowModelLightNode::Enter(const ::NRadEngine::SShowModelLightNodeData &) {}

void NRadEngine::CShowModelLightNode::Exit(const ::NRadEngine::SShowModelLightNodeData &) {}

namespace NRadEngine {
unsigned int CShowModelLightNode::Update(const SShowModelLightNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetLightEnabled(handle.Component(), data.light, data.show, data.hex);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ShowModelLightNode couldn't find actor %s, model %s", data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
