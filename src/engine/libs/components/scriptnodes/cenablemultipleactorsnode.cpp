#include "engine/libs/components/scriptnodes/cenablemultipleactorsnode.h"
#include "engine/libs/containers/cfixedstring.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableMultipleActorsNode::CEnableMultipleActorsNode() {}

namespace NRadEngine {
void CEnableMultipleActorsNode::Enter(const SEnableMultipleActorsNodeData &data) {
    for (unsigned __int64 i = 0; i < data.actors.Used(); ++i) {
        SActor actor;
        CncaGameSpace::MT *gs;
        if (!Actor(data.actors[i], gs, actor)) {
            do {
                CFixedStringT<256> actorname_(data.actors[i].String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "EnableMultipleActorsNode", context->currentnode, actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(),
                                        RAD_SYM("n/a").String());
                } while (0);
            } while (0);
            continue;
        }
        data.enable ? gs->DeferredEnableActor(actor) : gs->DeferredDisableActor(actor);
    }
}
}

void NRadEngine::CEnableMultipleActorsNode::Exit(const ::NRadEngine::SEnableMultipleActorsNodeData &) {}
unsigned int NRadEngine::CEnableMultipleActorsNode::Update(const ::NRadEngine::SEnableMultipleActorsNodeData &) { return 0; }
