#include "engine/libs/components/scriptnodes/cclearlayernode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/canimationcs.h"
#include "engine/libs/animation/data/sanimspecdata.h"
void NRadEngine::CClearLayerNode::Enter(const ::NRadEngine::SClearLayerNodeData &) {}

void NRadEngine::CClearLayerNode::Exit(const ::NRadEngine::SClearLayerNodeData &) {}

namespace NRadEngine {
unsigned int CClearLayerNode::Update(const SClearLayerNodeData &data)
{
    CComponentHandle<CAnimationCS> handle;
    ComponentHandle(handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ClearLayerNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String()); } while (0);
        return 0;
    }
    float blendp = 0.0f;
    float blends = 0.0f;
    SAnimSpecData::SetBlendCurves(data.blendcurvestyle, blendp, blends, data.blendcurvep, data.blendcurves);
    CAnimationCS::MT *cs = handle.ComponentSystem<CAnimationCS>();
    cs->DeferredClearLayer(handle.Component(), data.layer, data.cleartime * 0.033333f, blendp, blends);
    return 0;
}
}
