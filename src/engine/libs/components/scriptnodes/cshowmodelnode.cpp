#include "engine/libs/components/scriptnodes/cshowmodelnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CShowModelNode::CShowModelNode() {}
void NRadEngine::CShowModelNode::Enter(const ::NRadEngine::SShowModelNodeData &) {}

void NRadEngine::CShowModelNode::Exit(const ::NRadEngine::SShowModelNodeData &) {}

namespace NRadEngine {
unsigned int CShowModelNode::Update(const SShowModelNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actor, data.model);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredSetVisible(handle.Component(), data.show);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ ShowModelNode can't find actor or model ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tModel:            %s\n",
                            context->script->name.String(), context->currentnode, data.actor.String(), data.model.String()); } while (0);
    return 0;
}
}
