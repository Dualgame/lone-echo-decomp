#include "engine/libs/components/scriptnodes/csetanimationrealchannelnode.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CSetAnimationRealChannelNode::CSetAnimationRealChannelNode() : channel(0xffffffffffffffff) {}

namespace NRadEngine {
void CSetAnimationRealChannelNode::Enter(const SSetAnimationRealChannelNodeData &data) {
    ComponentHandle(hanim, data.actor, data.component);
    if (hanim.Valid()) {
        CAnimationCS::MT *animcs = hanim.ComponentSystem<CAnimationCS>();
        const CAnimController::EAnimatorType animtype = (CAnimController::EAnimatorType)data.type;
        if (!animcs->HasChannelID(hanim.Component(), data.channelid)) {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ CSetAnimationRealChannelNode has invalid channel ID ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tChannel:          %s\n",
                                    context->script->name.String(), context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.channelid.String());
            } while (0);
        }
        channel = animcs->GenerateRealAnimator(hanim.Component(), data.channelid, animtype, data.value, data.blend, data.persistent);
    } else {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CSetAnimationRealChannelNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    }
}
}

namespace NRadEngine {
void CSetAnimationRealChannelNode::Exit(const SSetAnimationRealChannelNodeData &data)
{
    if (hanim.Valid() && channel != -1) {
        CAnimationCS::MT *cs = hanim.ComponentSystem<CAnimationCS>();
        cs->TerminateRealAnimator(hanim.Component(), channel, 0);
    }
}
}

namespace NRadEngine {
unsigned int CSetAnimationRealChannelNode::Update(const SSetAnimationRealChannelNodeData &data) {
    if (!hanim.Valid())
        return 0;
    if (channel != 0xffffffffffffffff) {
        CAnimationCS::MT *animcs = hanim.ComponentSystem<CAnimationCS>();
        animcs->UpdateRealAnimator(hanim.Component(), channel, data.value, 1.0f);
    }
    return Time() < data.duration ? 1 : 0;
}
}
