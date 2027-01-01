#include "engine/libs/components/scriptnodes/csetsoundswitchnode.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetSoundSwitchNode::CSetSoundSwitchNode() {}
namespace NRadEngine {
void CSetSoundSwitchNode::Enter(const SSetSoundSwitchNodeData &data) {
    if (data.is2d) {
        CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
        soundplayer->SetSwitch2D(data.switchgroup, data.switchvalue);
    } else {
        CComponentHandle<CSoundCS> hsound;
        ComponentHandle(hsound, data.actor, kEmptySymbol);
        if (hsound.Valid()) {
            CSoundCS::MT *sounds = hsound.ComponentSystem<CSoundCS>();
            if (data.setonallemitters)
                sounds->DeferredSetSwitchOnAllEmitters(data.switchgroup, data.switchvalue);
            else
                sounds->DeferredSetSwitchOnActor(hsound.Component(), data.switchgroup, data.switchvalue);
        } else
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "SetSoundSwitchNode couldn't find actor %s sound component", data.actor.String());
            } while (0);
    }
}
}

void NRadEngine::CSetSoundSwitchNode::Exit(const ::NRadEngine::SSetSoundSwitchNodeData &) {}
unsigned int NRadEngine::CSetSoundSwitchNode::Update(const ::NRadEngine::SSetSoundSwitchNodeData &) { return 0; }
