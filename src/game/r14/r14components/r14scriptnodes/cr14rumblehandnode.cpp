#include "game/r14/r14components/r14scriptnodes/cr14rumblehandnode.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"

#include "game/r14/r14components/r14scriptnodes/cr14rumblehandnode.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14RumbleHandNode::Enter(const SR14RumbleHandNodeData &data) {
    if (data.arm >= 2) {
        rumble.Invalidate();
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RumbleHandNode has an invalid arm (%llu)", data.arm); } while (0);
        return;
    }
    ComponentHandle(rumble, data.actorname, data.componentname);
    if (!rumble.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RumbleHandNode couldn't find actor %s, rumble comp %s", data.actorname.String(), data.componentname.String()); } while (0);
        return;
    }
    runtimedata = data.shakedata;
    if (data.arm == 1) {
        runtimedata.righttouchmotor = runtimedata.lefttouchmotor;
        runtimedata.lefttouchmotor.amplitude = 0.0f;
    }
    shakeid = rumble.ComponentSystem<CR14RumbleCS>()->DeferredShake(rumble.Component(), runtimedata);
}
}}

#include "game/r14/r14components/r14scriptnodes/cr14rumblehandnode.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14RumbleHandNode::Exit(const SR14RumbleHandNodeData &) {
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
__int64 NRadEngine::NRadGame::CR14RumbleHandNode::Update(const NRadEngine::NRadGame::SR14RumbleHandNodeData &data)
{
    if (!rumble.Valid())
        return -1;

    if (!shakeid.Ready())
        return 0;

    NRadEngine::NRadGame::CR14RumbleCS::MT *rcs = rumble.ComponentSystem<NRadEngine::NRadGame::CR14RumbleCS>();

    if (!rcs->IsShakeActive(rumble.Component(), shakeid.Get()))
        return 0;

    rcs->DeferredUpdateShake(rumble.Component(), shakeid.Get(),
                            runtimedata.lefttouchmotor.amplitude,
                            runtimedata.righttouchmotor.amplitude);
    return 0;
}
}
