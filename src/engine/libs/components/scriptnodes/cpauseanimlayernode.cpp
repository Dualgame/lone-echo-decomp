#include "engine/libs/components/scriptnodes/cpauseanimlayernode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/canimationcs.h"
void NRadEngine::CPauseAnimLayerNode::Enter(const ::NRadEngine::SPauseAnimLayerNodeData &) {}

void NRadEngine::CPauseAnimLayerNode::Exit(const ::NRadEngine::SPauseAnimLayerNodeData &) {}

namespace NRadEngine {
unsigned int CPauseAnimLayerNode::Update(const SPauseAnimLayerNodeData &data)
{
    CComponentHandle<CAnimationCS> handle;
    ComponentHandle(handle, data.actorname, data.componentname);
    if (handle.Valid()) {
        CAnimationCS::MT *cs = handle.ComponentSystem<CAnimationCS>();
        cs->DeferredSetLayerPaused(handle.Component(), data.layer, !data.resume);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "PauseAnimLayerNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String()); } while (0);
    return 0;
}
}
