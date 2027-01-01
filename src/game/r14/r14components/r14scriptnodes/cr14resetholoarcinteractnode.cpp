#include "game/r14/r14components/r14scriptnodes/cr14resetholoarcinteractnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "engine/libs/components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ResetHoloArcInteractNode::CR14ResetHoloArcInteractNode() {}
void NRadEngine::NRadGame::CR14ResetHoloArcInteractNode::Enter(const ::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData &) {}

void NRadEngine::NRadGame::CR14ResetHoloArcInteractNode::Exit(const ::NRadEngine::NRadGame::SR14ResetHoloArcInteractNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14ResetHoloArcInteractNode::Update(const SR14ResetHoloArcInteractNodeData &data) {
    CComponentHandle<CR14HoloArcInteractCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        hcomp.ComponentSystem<CR14HoloArcInteractCS>()->DeferredReset(hcomp.Component());
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ResetHoloArcsInteractNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String());
        } while (0);
    return 0;
}
}
