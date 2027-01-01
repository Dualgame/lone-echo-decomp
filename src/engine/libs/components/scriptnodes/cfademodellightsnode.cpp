#include "engine/libs/components/scriptnodes/cfademodellightsnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cmodelcs.h"
void NRadEngine::CFadeModelLightsNode::Enter(const ::NRadEngine::SFadeModelLightsNodeData &) {}

void NRadEngine::CFadeModelLightsNode::Exit(const ::NRadEngine::SFadeModelLightsNodeData &) {}

namespace NRadEngine {
unsigned int CFadeModelLightsNode::Update(const SFadeModelLightsNodeData &data)
{
    CComponentHandle<CModelCS> handle;
    ComponentHandle(handle, data.actorname, data.componentname);
    if (handle.Valid()) {
        CModelCS::MT *cs = handle.ComponentSystem<CModelCS>();
        cs->DeferredFadeLights(handle.Component(), data.setname, data.fadein, data.fadetime);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "FadeModelLightsNode couldn't find actor %s, model %s", data.actorname.String(), data.componentname.String()); } while (0);
    return 0;
}
}
