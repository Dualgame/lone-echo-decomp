#include "game/r14/r14components/cr14rumblecs.h"
#include "components/cactorlodcs.h"

#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14components/r14scriptnodes/cr14rumblenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14rumblenode.h"
namespace NRadEngine { namespace NRadGame {
void CR14RumbleNode::Enter(const SR14RumbleNodeData &data) {
    if (data.condition == 0)
        return;
    ComponentHandle(rumble, data.actorname, data.componentname);
    if (!rumble.Valid())
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "R14RumbleNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    else {
        SR14RumbleData shakedata = data.shakedata;
        shakeid = rumble.ComponentSystem<CR14RumbleCS>()->DeferredShake(rumble.Component(), shakedata);
    }
}
}}

#include "game/r14/r14components/r14scriptnodes/cr14rumblenode.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14RumbleNode::Exit(const SR14RumbleNodeData &) {
    if (!rumble.Valid())
        return;
    CR14RumbleCS::MT *cs = rumble.ComponentSystem<CR14RumbleCS>();
    if (!shakeid.Ready())
        cs->DeferredRemoveFutureShake(rumble.Component(), shakeid);
    else
        cs->DeferredRemoveShake(rumble.Component(), shakeid.Get());
}
}}

namespace NRadEngine {
unsigned int NRadEngine::NRadGame::CR14RumbleNode::Update(const NRadEngine::NRadGame::SR14RumbleNodeData &data)
{
    if (!rumble.Valid())
        return 0;

    if (!shakeid.Ready())
        return 1;

    if (!data.condition)
        return 0;

    NRadEngine::NRadGame::CR14RumbleCS::MT *rcs = rumble.ComponentSystem<NRadEngine::NRadGame::CR14RumbleCS>();

    if (!rcs->IsShakeActive(rumble.Component(), shakeid.data))
        return 0;

    rcs->DeferredUpdateShake(rumble.Component(), shakeid.data,
                            data.shakedata.lefttouchmotor.amplitude,
                            data.shakedata.righttouchmotor.amplitude);
    return 1;
}
}
