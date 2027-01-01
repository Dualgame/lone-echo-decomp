#include "engine/libs/components/scriptnodes/csetsoundrtpcnode.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetSoundRtpcNode::CSetSoundRtpcNode() {}
namespace NRadEngine {
void CSetSoundRtpcNode::Enter(const SSetSoundRtpcNodeData &data) {
    CComponentHandle<CSoundCS> hsound;
    ComponentHandle(hsound, data.actor, kEmptySymbol);
    CComponentHandle<CAnimationCS> hanim;
    ComponentHandle(hanim, data.actor, kEmptySymbol);
    if (hsound.Valid()) {
        CSoundCS::MT *sounds = hsound.ComponentSystem<CSoundCS>();
        if (data.isglobal)
            sounds->DeferredSetGlobalParameter(data.rtpcname, data.rtpcvalue);
        else if (data.attach != kEmptySymbol)
            sounds->DeferredSetJointParameter(hsound.Component(), hanim, data.rtpcname, data.rtpcvalue, data.attach);
        else
            sounds->DeferredSetActorParameter(hsound.Component(), data.rtpcname, data.rtpcvalue);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "SetSoundRtpcNode couldn't find actor %s sound component", data.actor.String());
        } while (0);
}
}

void NRadEngine::CSetSoundRtpcNode::Exit(const ::NRadEngine::SSetSoundRtpcNodeData &) {}
unsigned int NRadEngine::CSetSoundRtpcNode::Update(const ::NRadEngine::SSetSoundRtpcNodeData &) { return 0; }
