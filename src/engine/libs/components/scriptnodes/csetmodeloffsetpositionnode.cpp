#include "engine/libs/components/scriptnodes/csetmodeloffsetpositionnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"
void NRadEngine::CSetModelOffsetPositionNode::Enter(const ::NRadEngine::SSetModelOffsetPositionNodeData &) {}

void NRadEngine::CSetModelOffsetPositionNode::Exit(const ::NRadEngine::SSetModelOffsetPositionNodeData &) {}

namespace NRadEngine {
unsigned int CSetModelOffsetPositionNode::Update(const SSetModelOffsetPositionNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetOffsetPosition(handle.Component(), C3Vector(data.x, data.y, data.z));
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetModelOffsetPositionNode couldn't find actor %s, model %s", data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
