#include "engine/libs/components/scriptnodes/cunregistersoundrtpcquerynode.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CUnregisterSoundRtpcQueryNode::CUnregisterSoundRtpcQueryNode() {}

namespace NRadEngine {
void CUnregisterSoundRtpcQueryNode::Enter(const SUnregisterSoundRtpcQueryNodeData &data) {
    CComponentHandle<CSoundCS> hsound;
    ComponentHandle(hsound, data.actor, data.component);
    if (!hsound.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "UnregisterSoundRtpcQuery", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    else {
        CSoundCS::MT *sounds = hsound.ComponentSystem<CSoundCS>();
        sounds->DeferredUnregisterParameter(hsound.Component(), data.rtpcid);
    }
}
}

void NRadEngine::CUnregisterSoundRtpcQueryNode::Exit(const ::NRadEngine::SUnregisterSoundRtpcQueryNodeData &) {}
unsigned int NRadEngine::CUnregisterSoundRtpcQueryNode::Update(const ::NRadEngine::SUnregisterSoundRtpcQueryNodeData &) { return 0; }
