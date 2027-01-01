#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/scriptnodes/ccontrollershakenode.h"
#include "components/scriptnodes/ccontrollershakenode.h"
#include "components/cinputcs.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"

namespace NRadEngine {
void CControllerShakeNode::Enter(const SControllerShakeNodeData &data) {
    SComponentNodeUtils::ComponentHandle(*context, input, data.actorname, data.componentname);
    if (!input.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "ControllerShakeNode couldn't find actor %s, input %s", data.actorname.String(), data.componentname.String()); } while (0);
        return;
    }
    SControllerShakeData shakedata = data.shakedata;
    shakeid = input.ComponentSystem<CInputCS>()->DeferredShake(input.Component(), shakedata);
}
}

namespace NRadEngine {
void CControllerShakeNode::Exit(const SControllerShakeNodeData &data) {
    if (!shakeid.Ready())
        return;
    if (!input.Valid())
        return;
    CInputCS::MT *ics = input.ComponentSystem<CInputCS>();
    ics->DeferredRemoveShake(input.Component(), shakeid.Get());
}
}

namespace NRadEngine {
unsigned int CControllerShakeNode::Update(const SControllerShakeNodeData &data) {
    if (!shakeid.Ready())
        return 1;
    if (!input.Valid())
        return 0;
    CInputCS::MT *ics = input.ComponentSystem<CInputCS>();
    if (!ics->IsShakeActive(input.Component(), shakeid.Get()))
        return 0;
    ics->DeferredUpdateShake(input.Component(), shakeid.Get(), data.shakedata);
    return 1;
}
}
