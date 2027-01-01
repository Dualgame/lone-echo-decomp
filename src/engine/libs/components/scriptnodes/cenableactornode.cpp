#include "engine/libs/components/scriptnodes/cenableactornode.h"
#include "engine/libs/containers/cfixedstring.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableActorNode::CEnableActorNode() {}

namespace NRadEngine {
void CEnableActorNode::Enter(const SEnableActorNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actor, gs, actor)) {
        do {
            CFixedStringT<256> actorname(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableActorNode", context->currentnode, actorname.SubString(actorname.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(),
                                    RAD_SYM("n/a").String());
            } while (0);
        } while (0);
    } else if (data.enable) {
        gs->DeferredEnableActor(actor);
    } else {
        gs->DeferredDisableActor(actor);
    }
}
}

void NRadEngine::CEnableActorNode::Exit(const ::NRadEngine::SEnableActorNodeData &) {}
unsigned int NRadEngine::CEnableActorNode::Update(const ::NRadEngine::SEnableActorNodeData &) { return 0; }
