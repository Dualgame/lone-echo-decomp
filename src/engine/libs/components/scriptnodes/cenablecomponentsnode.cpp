#include "engine/libs/components/scriptnodes/cenablecomponentsnode.h"
#include "engine/libs/components/ccomponentsystem.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableComponentsNode::CEnableComponentsNode() {}

namespace NRadEngine {
void CEnableComponentsNode::Enter(const SEnableComponentsNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actor, gs, actor)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "EnableComponentsNode couldn't find actor '%s'", data.actor.String()); } while (0);
        return;
    }
    CComponentSystemMT *cs = gs->FindComponentSystemMT(data.type);
    if (!cs) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "EnableComponentsNode couldn't find a component system of type '%s'", data.type.String()); } while (0);
        return;
    }
    SComponentID id;
    if (!cs->FirstActorComponent(actor, id)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "EnableComponentsNode couldn't any components of type '%s' on actor '%s'", data.type.String(), data.actor.String()); } while (0);
        return;
    }
    do {
        SCompactPoolHandle hcomponent;
        hcomponent = cs->Component(id.actor, id.componentname);
        if (data.enable)
            cs->DeferredEnableComponent(hcomponent, (EComponentEnableCategory)1);
        else
            cs->DeferredDisableComponent(hcomponent, (EComponentEnableCategory)1);
    } while (cs->NextActorComponent(id));
}
}

void NRadEngine::CEnableComponentsNode::Exit(const ::NRadEngine::SEnableComponentsNodeData &) {}
unsigned int NRadEngine::CEnableComponentsNode::Update(const ::NRadEngine::SEnableComponentsNodeData &) { return 0; }
