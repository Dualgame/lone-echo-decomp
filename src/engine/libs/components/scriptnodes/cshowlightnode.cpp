#include "engine/libs/components/scriptnodes/cshowlightnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/clightcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CShowLightNode::CShowLightNode() {}
void NRadEngine::CShowLightNode::Enter(const ::NRadEngine::SShowLightNodeData &) {}

void NRadEngine::CShowLightNode::Exit(const ::NRadEngine::SShowLightNodeData &) {}

namespace NRadEngine {
unsigned int CShowLightNode::Update(const SShowLightNodeData &data)
{
    CComponentHandle<CLightCS> handle;
    ComponentHandle(handle, data.actor, data.light);
    if (handle.Valid()) {
        CLightCS::MT *cs = handle.ComponentSystem<CLightCS>();
        cs->DeferredSetEnabled(handle.Component(), data.show);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ShowLightNode couldn't find actor %s, light %s", data.actor.String(), data.light.String()); } while (0);
    return 0;
}
}
