#include "engine/libs/components/scriptnodes/cenablecomponentnode.h"
#include "engine/libs/components/ccomponentsystem.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableComponentNode::CEnableComponentNode() {}
namespace NRadEngine {
void CEnableComponentNode::Enter(const SEnableComponentNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actor, gs, actor)) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableComponentNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    CComponentSystemMT *cs = gs->FindComponentSystemMT(data.type);
    if (cs == nullptr) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tGameSpace:        %s\n\tComponent System: %s\n",
                                context->script->name.String(), data.type.String(), context->currentnode, data.actor.String(), gs->LevelNameStr(), data.component.String());
        } while (0);
        return;
    }
    const SCompactPoolHandle component = cs->Component(actor, data.component);
    if (!cs->IsComponentValid(component)) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableComponentNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    if (data.enable)
        cs->DeferredEnableComponent(component, eEnableComponent);
    else
        cs->DeferredDisableComponent(component, eEnableComponent);
}
}

void NRadEngine::CEnableComponentNode::Exit(const ::NRadEngine::SEnableComponentNodeData &) {}
unsigned int NRadEngine::CEnableComponentNode::Update(const ::NRadEngine::SEnableComponentNodeData &) { return 0; }
