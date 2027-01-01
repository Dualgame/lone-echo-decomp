#include "engine/libs/components/scriptnodes/cplaysoundnode.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundplayer.h"

NRadEngine::CPlaySoundNode::CPlaySoundNode() {}

namespace NRadEngine {
void CPlaySoundNode::Enter(const SPlaySoundNodeData &data) {
    CComponentHandle<CSoundCS> hsound;
    ComponentHandle(hsound, data.actor, kEmptySymbol);
    CComponentHandle<CModelCS> hmodel;
    ComponentHandle(hmodel, data.actor, kEmptySymbol);
    CComponentHandle<CAnimationCS> hanim;
    ComponentHandle(hanim, data.actor, kEmptySymbol);
    if (hsound.Valid()) {
        CSoundCS::MT *scs = hsound.ComponentSystem<CSoundCS>();
        if (data.attach != kEmptySymbol)
            handlefuture = scs->DeferredPlaySoundAtAttach(hsound.Component(), hmodel, hanim, data.sound, data.attach, data.isrefpoint, data.rampin, Time());
        else
            handlefuture = scs->DeferredPlaySound(hsound.Component(), data.sound, data.rampin, Time());
    } else {
        handlefuture.Set(nullptr);
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "PlaySoundNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CSoundCS::Identity_().String());
            } while (0);
        } while (0);
    }
}
}

namespace NRadEngine {
void CPlaySoundNode::Exit(const SPlaySoundNodeData &data) {
    if (!handlefuture.Ready())
        return;
    SSoundHandle *handle = handlefuture.Get();
    if (!handle || !handle->Valid() || !handle->sound)
        return;
    if (data.stoponexit)
        handle->sound->Stop(data.rampout, 0);
}
unsigned int CPlaySoundNode::Update(const SPlaySoundNodeData &data) {
    if (!data.wait)
        return 0;
    if (!handlefuture.Ready())
        return 1;
    SSoundHandle *handle = handlefuture.Get();
    if (!handle || !handle->Valid() || !handle->sound)
        return 0;
    return !handle->sound->Stopped();
}
}
