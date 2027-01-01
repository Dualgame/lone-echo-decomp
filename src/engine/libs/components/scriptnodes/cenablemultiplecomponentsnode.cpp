#include "engine/libs/components/scriptnodes/cenablemultiplecomponentsnode.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/containers/cfixedtable.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableMultipleComponentsNode::CEnableMultipleComponentsNode() {}
namespace NRadEngine {
void CEnableMultipleComponentsNode::Enter(const SEnableMultipleComponentsNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actor, gs, actor)) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableMultipleComponentsNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("n/a").String());
            } while (0);
        } while (0);
        return;
    }
    CComponentSystemMT *cs = gs->FindComponentSystemMT(data.type);
    if (cs == nullptr) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "EnableMultipleComponentsNode couldn't find a component system of type '%s'",
                                data.type.String());
        } while (0);
        return;
    }
    for (unsigned __int64 i = 0; i < data.components.Used(); ++i) {
        const SCompactPoolHandle component = cs->Component(actor, data.components[i]);
        if (!cs->IsComponentValid(component)) {
            do {
                CFixedStringT<256> actorname_(data.actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "EnableMultipleComponentsNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.components[i].String());
                } while (0);
            } while (0);
            continue;
        }
        if (data.enable)
            cs->DeferredEnableComponent(component, eEnableComponent);
        else
            cs->DeferredDisableComponent(component, eEnableComponent);
    }
}
}

void NRadEngine::CEnableMultipleComponentsNode::Exit(const ::NRadEngine::SEnableMultipleComponentsNodeData &) {}
unsigned int NRadEngine::CEnableMultipleComponentsNode::Update(const ::NRadEngine::SEnableMultipleComponentsNodeData &) { return 0; }
